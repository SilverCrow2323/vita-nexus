#ifndef SPDW_USB_BRIDGE_STATE_H
#define SPDW_USB_BRIDGE_STATE_H
#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SPDW_USB_DISARMED = 0, SPDW_USB_ARMED, SPDW_USB_STARTING,
    SPDW_USB_ACTIVE, SPDW_USB_STOPPING, SPDW_USB_ERROR
} SpdwUsbState;

typedef enum {
    SPDW_USB_EVENT_TICK = 0, SPDW_USB_EVENT_CABLE_CONNECTED,
    SPDW_USB_EVENT_CABLE_DISCONNECTED, SPDW_USB_EVENT_MANUAL_CONNECT,
    SPDW_USB_EVENT_MANUAL_STOP, SPDW_USB_EVENT_AUTO_ENABLE,
    SPDW_USB_EVENT_AUTO_DISABLE, SPDW_USB_EVENT_START_SUCCEEDED,
    SPDW_USB_EVENT_START_FAILED, SPDW_USB_EVENT_STOP_SUCCEEDED,
    SPDW_USB_EVENT_STOP_FAILED, SPDW_USB_EVENT_RETRY
} SpdwUsbEvent;

typedef enum {
    SPDW_USB_CABLE_UNKNOWN = -1, SPDW_USB_CABLE_ABSENT = 0,
    SPDW_USB_CABLE_PRESENT = 1
} SpdwUsbCable;

typedef enum {
    SPDW_USB_ACTION_NONE = 0, SPDW_USB_ACTION_START, SPDW_USB_ACTION_STOP
} SpdwUsbAction;

typedef struct {
    SpdwUsbState state;
    SpdwUsbCable cable;
    int auto_connect;
    int manual_controls;
    int last_error;
    int stop_after_start;
} SpdwUsbController;

void spdw_usb_init(SpdwUsbController *controller, int auto_connect, int manual_controls);
SpdwUsbAction spdw_usb_dispatch(SpdwUsbController *controller, SpdwUsbEvent event, int error_code);
const char *spdw_usb_state_name(SpdwUsbState state);

#ifdef __cplusplus
}
#endif
#endif
