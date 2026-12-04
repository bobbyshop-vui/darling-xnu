#include <darling/emulation/xnu_syscall/bsd/impl/bsdthread/pthread_canceled.h>

#include <stddef.h>
#include <sys/errno.h>

#include <darling/emulation/common/base.h>
#include <darling/emulation/conversion/errno.h>
#include <darling/emulation/linux_premigration/linux-syscalls/linux.h>
#include <darling/emulation/xnu_syscall/bsd/impl/bsdthread/bsdthread_create.h>

long sys_pthread_canceled(int action)
{
	// Threads can't be marked as canceled yet, so there is nothing to ask
	// darlingserver. Every cancelable syscall (open, read, write, close...)
	// comes here first.
	if (action == 0)
		return -EINVAL;

	return -ENOSYS;
}
