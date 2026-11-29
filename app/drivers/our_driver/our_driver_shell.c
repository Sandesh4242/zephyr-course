#include <zephyr/shell/shell.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/device.h>
#include "our_driver_api.h"
#include <stdlib.h>

static const struct device *driver = DEVICE_DT_GET(DT_NODELABEL(our_driver_inst));

static int cmd_fetch(const struct shell *sh, int argc, char **argv)
{
    int ret = sensor_sample_fetch(driver);
    shell_print(sh, "sensor_sample_fetch: %d", ret);
    return 0;
}

static int cmd_read(const struct shell *sh, int argc, char **argv)
{
    struct sensor_value val;
    int ret = sensor_channel_get(driver, SENSOR_CHAN_ALL, &val);
    shell_print(sh, "sensor_channel_get: %d (val1=%d, val2=%d)",
                ret, val.val1, val.val2);
    return 0;
}

static int cmd_info(const struct shell *sh, int argc, char **argv)
{
    shell_print(sh, "Device name: %s", driver->name);
    shell_print(sh, "Device ready: %s",
                device_is_ready(driver) ? "yes" : "no");
    return 0;
}

static int cmd_set(const struct shell *sh, int argc, char **argv)
{
    unsigned long val = strtoul(argv[1], NULL, 0);
    if (val > 255) {
        shell_error(sh, "Value out of range (0-255)");
        return -EINVAL;
    }
    our_driver_set_brightness(driver, (uint8_t)val);
    shell_print(sh, "Brightness set to 0x%02x", (uint8_t)val);
    return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sensorroot_subcmds,
    SHELL_CMD_ARG(fetch, NULL, "Call sensor_sample_fetch()", cmd_fetch, 1, 0),
    SHELL_CMD_ARG(read, NULL, "Call sensor_channel_get() and print result", cmd_read, 1, 0),
    SHELL_CMD_ARG(info, NULL, "Print device name and ready state", cmd_info, 1, 0),
    SHELL_CMD_ARG(set, NULL, "Set brightness (0-255): sensorroot set <value>", cmd_set, 2, 0),
    SHELL_SUBCMD_SET_END,
);

SHELL_CMD_REGISTER(sensorroot, &sensorroot_subcmds, "Sensor driver shell commands", NULL);
