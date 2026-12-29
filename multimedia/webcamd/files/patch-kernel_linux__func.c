--- kernel/linux_func.c.orig	2022-07-13 16:52:22 UTC
+++ kernel/linux_func.c
@@ -2928,12 +2928,32 @@ power_supply_get_drvdata(struct power_supply *psy)
 	return (NULL);
 }
 
+static int
+led_classdev_register_common(struct device *parent, struct led_classdev *led_cdev)
+{
+	struct device *dev;
+
+	if (led_cdev == NULL)
+		return (-EINVAL);
+
+	dev = kzalloc(sizeof(*dev), GFP_KERNEL);
+	if (dev == NULL)
+		return (-ENOMEM);
+
+	dev->parent = parent;
+	if (led_cdev->name != NULL)
+		snprintf(dev->name, sizeof(dev->name), "%s", led_cdev->name);
+
+	led_cdev->dev = dev;
+	return (0);
+}
+
 int
 led_classdev_register_ext(struct device *parent,
 			  struct led_classdev *led_cdev,
 			  struct led_init_data *init_data)
 {
-	return (0);
+	return (led_classdev_register_common(parent, led_cdev));
 }
 
 int
@@ -2941,25 +2961,29 @@ devm_led_classdev_register_ext(struct device *parent,
 			       struct led_classdev *led_cdev,
 			       struct led_init_data *init_data)
 {
-	return (0);
+	return (led_classdev_register_common(parent, led_cdev));
 }
 
 int
 devm_of_led_classdev_register(struct device *parent, struct device_node *node, struct led_classdev *led_cdev)
 {
-	return (0);
+	return (led_classdev_register_common(parent, led_cdev));
 }
 
 int
 of_led_classdev_register(struct device *parent, struct device_node *node, struct led_classdev *led_cdev)
 {
-	return (0);
+	return (led_classdev_register_common(parent, led_cdev));
 }
 
 void
 led_classdev_unregister(struct led_classdev *led_cdev)
 {
+	if (led_cdev == NULL)
+		return;
 
+	kfree(led_cdev->dev);
+	led_cdev->dev = NULL;
 }
 
 void
