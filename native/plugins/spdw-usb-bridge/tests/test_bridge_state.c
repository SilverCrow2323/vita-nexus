#include "bridge_state.h"
#include <assert.h>
#include <stdio.h>

static void test_auto_cycle(void) {
    SpdwUsbController c;
    spdw_usb_init(&c, 1, 1);
    assert(c.state == SPDW_USB_ARMED);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_CONNECTED, 0) == SPDW_USB_ACTION_START);
    assert(c.state == SPDW_USB_STARTING);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_START_SUCCEEDED, 0);
    assert(c.state == SPDW_USB_ACTIVE);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_DISCONNECTED, 0) == SPDW_USB_ACTION_STOP);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_STOP_SUCCEEDED, 0);
    assert(c.state == SPDW_USB_ARMED);
}
static void test_manual_mode(void) {
    SpdwUsbController c;
    spdw_usb_init(&c, 0, 1);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_CONNECTED, 0);
    assert(c.state == SPDW_USB_DISARMED);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_MANUAL_CONNECT, 0) == SPDW_USB_ACTION_NONE);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_AUTO_ENABLE, 0);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_MANUAL_CONNECT, 0) == SPDW_USB_ACTION_START);
}
static void test_unknown_cable_never_autostarts(void) {
    SpdwUsbController c;
    spdw_usb_init(&c, 1, 1);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_TICK, 0) == SPDW_USB_ACTION_NONE);
    assert(c.state == SPDW_USB_ARMED);
}
static void test_manual_can_be_disabled(void) {
    SpdwUsbController c;
    spdw_usb_init(&c, 1, 0);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_CONNECTED, 0);
    assert(c.state == SPDW_USB_STARTING);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_MANUAL_STOP, 0) == SPDW_USB_ACTION_NONE);
}
static void test_failed_start_retry(void) {
    SpdwUsbController c;
    spdw_usb_init(&c, 1, 1);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_CONNECTED, 0);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_START_FAILED, -42);
    assert(c.state == SPDW_USB_ERROR && c.last_error == -42);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_RETRY, 0) == SPDW_USB_ACTION_START);
}
static void test_failed_stop_is_error(void) {
    SpdwUsbController c;
    spdw_usb_init(&c, 1, 1);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_CONNECTED, 0);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_START_SUCCEEDED, 0);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_MANUAL_STOP, 0);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_STOP_FAILED, -9);
    assert(c.state == SPDW_USB_ERROR && c.last_error == -9);
}
static void test_unplug_during_start(void) {
    SpdwUsbController c;
    spdw_usb_init(&c, 1, 1);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_CONNECTED, 0);
    spdw_usb_dispatch(&c, SPDW_USB_EVENT_CABLE_DISCONNECTED, 0);
    assert(c.state == SPDW_USB_ARMED);
    assert(spdw_usb_dispatch(&c, SPDW_USB_EVENT_START_SUCCEEDED, 0) == SPDW_USB_ACTION_NONE);
}
int main(void) {
    test_auto_cycle();
    test_manual_mode();
    test_unknown_cable_never_autostarts();
    test_manual_can_be_disabled();
    test_failed_start_retry();
    test_failed_stop_is_error();
    test_unplug_during_start();
    puts("SPDW USB Bridge state tests: 7/7 passed");
    return 0;
}
