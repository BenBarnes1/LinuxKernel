#include <linux/module.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>

#define MSG "Hello from Kernel Space!\n"

static ssize_t misc_read(struct file *file, char __user *buf, size_t count, loff_t *ppos) {
    int len = strlen(MSG);
    if (*ppos >= len) return 0;
    if (count > len - *ppos) count = len - *ppos;
    if (copy_to_user(buf, MSG + *ppos, count)) return -EFAULT;
    *ppos += count;
    return count;
}

static ssize_t misc_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos) {
    pr_info("Misc Driver Received %zu bytes from User\n", count);
    return count;
}

static const struct file_operations misc_fops = {
    .owner = THIS_MODULE,
    .read = misc_read,
    .write = misc_write,
};

static struct miscdevice misc_dev = {
    .minor = MISC_DYNAMIC_MINOR,
    .name = "misc-module",
    .fops = &misc_fops,
};

static int __init misc_init(void) { return misc_register(&misc_dev); }
static void __exit misc_exit(void) { misc_deregister(&misc_dev); }

module_init(misc_init);
module_exit(misc_exit);
MODULE_LICENSE("GPL");
