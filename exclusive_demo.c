#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/mutex.h>
#include <linux/preempt.h>

static DEFINE_MUTEX(mylock);

static int __init ex_init(void)
{
    printk(KERN_INFO "Module loading started\n");

    /*
     * ==============================
     * 1. PROCESS / THREAD EXCLUSIVITY
     * ==============================
     * Only one thread can enter this section at a time
     */
    mutex_lock(&mylock);

    printk(KERN_INFO "Inside mutex protected (thread exclusive) section\n");

    mutex_unlock(&mylock);

    /*
     * ==============================
     * 2. CPU LEVEL EXCLUSIVITY
     * ==============================
     * Prevents context switching on this CPU
     */

    preempt_disable();  // CPU-level exclusivity start

    printk(KERN_INFO "Inside CPU exclusive section (no preemption allowed)\n");

    preempt_enable();   // CPU-level exclusivity end

    printk(KERN_INFO "Module loaded successfully\n");

    return 0;
}

static void __exit ex_exit(void)
{
    printk(KERN_INFO "Module exiting\n");
}

module_init(ex_init);
module_exit(ex_exit);

MODULE_LICENSE("GPL");
