/*
 * fall-detect: edge-AI fall detection on NUCLEO-N657X0-Q.
 *
 * Step 1 skeleton: boot banner and a heartbeat LED, proving the app
 * builds, flashes and runs on its own before sensors are added.
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(fall_detect, LOG_LEVEL_INF);

#define HEARTBEAT_PERIOD_MS 500

static const struct gpio_dt_spec heartbeat_led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int main(void)
{
	LOG_INF("fall-detect starting on %s", CONFIG_BOARD_TARGET);

	if (!gpio_is_ready_dt(&heartbeat_led)) {
		LOG_ERR("heartbeat LED %s not ready", heartbeat_led.port->name);
		return -ENODEV;
	}

	int ret = gpio_pin_configure_dt(&heartbeat_led, GPIO_OUTPUT_INACTIVE);
	if (ret < 0) {
		LOG_ERR("failed to configure heartbeat LED: %d", ret);
		return ret;
	}

	uint32_t beats = 0U;

	while (true) {
		gpio_pin_toggle_dt(&heartbeat_led);

		/* One log line every 10 s: shows the app is alive without flooding the console. */
		if ((++beats % (10000U / HEARTBEAT_PERIOD_MS)) == 0U) {
			LOG_INF("alive, uptime %lld ms", k_uptime_get());
		}

		k_msleep(HEARTBEAT_PERIOD_MS);
	}

	return 0;
}
