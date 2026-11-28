#include "bridge_state.h"

static SpdwUsbAction request_start(SpdwUsbController *c) {
    if ((c->state != SPDW_USB_ARMED && c->state != SPDW_USB_DISARMED) ||
        c->cable != SPDW_USB_CABLE_PRESENT)
        return SPDW_USB_ACTION_NONE;
    c->state = SPDW_USB_STARTING;
    c->last_error = 0;
    c->stop_after_start = 0;
    return SPDW_USB_ACTION_START;
}

static SpdwUsbAction request_stop(SpdwUsbController *c) {
    if (c->state != SPDW_USB_ACTIVE)
        return SPDW_USB_ACTION_NONE;
    c->state = SPDW_USB_STOPPING;
    return SPDW_USB_ACTION_STOP;
}

void spdw_usb_init(SpdwUsbController *c, int auto_connect, int manual_controls) {
    if (!c) return;
    c->state = auto_connect ? SPDW_USB_ARMED : SPDW_USB_DISARMED;
    c->cable = SPDW_USB_CABLE_UNKNOWN;
    c->auto_connect = auto_connect ? 1 : 0;
    c->manual_controls = manual_controls ? 1 : 0;
    c->last_error = 0;
    c->stop_after_start = 0;
}

SpdwUsbAction spdw_usb_dispatch(SpdwUsbController *c, SpdwUsbEvent event, int error_code) {
    if (!c) return SPDW_USB_ACTION_NONE;
    switch (event) {
    case SPDW_USB_EVENT_CABLE_CONNECTED:
        c->cable = SPDW_USB_CABLE_PRESENT;
        if (c->state == SPDW_USB_STARTING) c->stop_after_start = 0;
        return (c->auto_connect && c->state == SPDW_USB_ARMED) ? request_start(c) : SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_CABLE_DISCONNECTED:
        c->cable = SPDW_USB_CABLE_ABSENT;
        if (c->state == SPDW_USB_ACTIVE) return request_stop(c);
        if (c->state == SPDW_USB_STARTING) c->stop_after_start = 1;
        return SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_MANUAL_CONNECT:
        return c->manual_controls ? request_start(c) : SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_MANUAL_STOP:
        if (!c->manual_controls) return SPDW_USB_ACTION_NONE;
        if (c->state == SPDW_USB_STARTING) { c->stop_after_start = 1; return SPDW_USB_ACTION_NONE; }
        return request_stop(c);
    case SPDW_USB_EVENT_AUTO_ENABLE:
        c->auto_connect = 1;
        if (c->state == SPDW_USB_DISARMED) c->state = SPDW_USB_ARMED;
        return c->cable == SPDW_USB_CABLE_PRESENT ? request_start(c) : SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_AUTO_DISABLE:
        c->auto_connect = 0;
        if (c->state == SPDW_USB_ARMED) c->state = SPDW_USB_DISARMED;
        return SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_START_SUCCEEDED:
        if (c->state != SPDW_USB_STARTING) return SPDW_USB_ACTION_NONE;
        c->state = SPDW_USB_ACTIVE;
        c->last_error = 0;
        if (c->stop_after_start || c->cable == SPDW_USB_CABLE_ABSENT) {
            c->stop_after_start = 0;
            return request_stop(c);
        }
        return SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_START_FAILED:
        if (c->state != SPDW_USB_STARTING) return SPDW_USB_ACTION_NONE;
        c->last_error = error_code;
        c->stop_after_start = 0;
        c->state = SPDW_USB_ERROR;
        return SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_STOP_SUCCEEDED:
        if (c->state != SPDW_USB_STOPPING) return SPDW_USB_ACTION_NONE;
        c->state = c->auto_connect ? SPDW_USB_ARMED : SPDW_USB_DISARMED;
        c->last_error = 0;
        return SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_STOP_FAILED:
        if (c->state != SPDW_USB_STOPPING) return SPDW_USB_ACTION_NONE;
        c->last_error = error_code;
        c->state = SPDW_USB_ERROR;
        return SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_RETRY:
        if (c->state != SPDW_USB_ERROR) return SPDW_USB_ACTION_NONE;
        c->last_error = 0;
        c->state = c->auto_connect ? SPDW_USB_ARMED : SPDW_USB_DISARMED;
        return (c->cable == SPDW_USB_CABLE_PRESENT && (c->auto_connect || c->manual_controls)) ? request_start(c) : SPDW_USB_ACTION_NONE;
    case SPDW_USB_EVENT_TICK:
    default:
        return SPDW_USB_ACTION_NONE;
    }
}

const char *spdw_usb_state_name(SpdwUsbState state) {
    switch (state) {
    case SPDW_USB_DISARMED: return "DISARMED";
    case SPDW_USB_ARMED: return "ARMED";
    case SPDW_USB_STARTING: return "STARTING";
    case SPDW_USB_ACTIVE: return "ACTIVE";
    case SPDW_USB_STOPPING: return "STOPPING";
    case SPDW_USB_ERROR: return "ERROR";
    default: return "UNKNOWN";
    }
}
