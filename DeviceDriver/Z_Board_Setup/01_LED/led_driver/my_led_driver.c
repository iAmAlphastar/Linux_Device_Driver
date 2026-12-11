#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/gpio/consumer.h>
#include <linux/sysfs.h>

struct my_led_data {
	struct gpio_desc *gpio;
	bool state;
};

/* ---------- sysfs interface ---------- */

static ssize_t led_state_show(struct device *dev,
			      struct device_attribute *attr, char *buf)
{
	struct my_led_data *led = dev_get_drvdata(dev);
	return sysfs_emit(buf, "%d\n", led->state);
}

static ssize_t led_state_store(struct device *dev,
			       struct device_attribute *attr,
			       const char *buf, size_t count)
{
	struct my_led_data *led = dev_get_drvdata(dev);
	bool val;
	int ret;

	ret = kstrtobool(buf, &val);
	if (ret)
		return ret;

	gpiod_set_value(led->gpio, val);
	led->state = val;

	return count;
}

static DEVICE_ATTR_RW(led_state);

static struct attribute *my_led_attrs[] = {
	&dev_attr_led_state.attr,
	NULL,
};
ATTRIBUTE_GROUPS(my_led);

/* ---------- probe / remove ---------- */

static int my_led_probe(struct platform_device *pdev)
{
	struct my_led_data *led;
	struct device *dev = &pdev->dev;
	int ret;

	led = devm_kzalloc(dev, sizeof(*led), GFP_KERNEL);
	if (!led)
		return -ENOMEM;

	/* Request GPIO from Device Tree "led-gpios" property */
	led->gpio = devm_gpiod_get(dev, "led", GPIOD_OUT_LOW);
	if (IS_ERR(led->gpio)) {
		dev_err(dev, "Failed to get LED GPIO: %ld\n",
			PTR_ERR(led->gpio));
		return PTR_ERR(led->gpio);
	}

	led->state = false;
	platform_set_drvdata(pdev, led);

	/* Create sysfs files */
	ret = sysfs_create_groups(&dev->kobj, my_led_groups);
	if (ret) {
		dev_err(dev, "Failed to create sysfs group\n");
		return ret;
	}

	dev_info(dev, "LED driver probed successfully (BCM 23)\n");
	return 0;
}

static int my_led_remove(struct platform_device *pdev)
{
	struct my_led_data *led = platform_get_drvdata(pdev);

	sysfs_remove_groups(&pdev->dev.kobj, my_led_groups);
	gpiod_set_value(led->gpio, 0);

	dev_info(&pdev->dev, "LED driver removed\n");
	return 0;
}

/* ---------- OF match table ---------- */

static const struct of_device_id my_led_of_match[] = {
	{ .compatible = "custom,gpio-led" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, my_led_of_match);

/* ---------- platform driver ---------- */

static struct platform_driver my_led_driver = {
	.probe  = my_led_probe,
	.remove = my_led_remove,
	.driver = {
		.name           = "my_led_driver",
		.of_match_table = my_led_of_match,
		.owner          = THIS_MODULE,
	},
};

module_platform_driver(my_led_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Anjaneya");
MODULE_DESCRIPTION("Platform driver for GPIO LED via Device Tree");
