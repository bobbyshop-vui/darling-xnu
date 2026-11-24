#ifndef DARLING_CONVERSION_XATTR_XATTR_ERRNO
#define DARLING_CONVERSION_XATTR_XATTR_ERRNO

#include <sys/errno.h>
#include <darling/emulation/conversion/errno.h>

// Linux errno values (the BSD ones from sys/errno.h differ).
#define XATTR_LINUX_ENODATA     61
#define XATTR_LINUX_EOPNOTSUPP  95

static inline int xattr_name_has_linux_namespace(const char* name)
{
	static const char* const prefixes[] = { "user.", "trusted.", "security.", "system." };
	for (unsigned i = 0; i < sizeof(prefixes) / sizeof(prefixes[0]); i++)
	{
		const char* p = prefixes[i];
		const char* n = name;
		while (*p && *n == *p)
			p++, n++;
		if (*p == '\0')
			return 1;
	}
	return 0;
}

// Converts a failed Linux xattr read/remove into what macOS returns.
// macOS reports a missing attribute as ENOATTR, Linux as ENODATA. Linux also
// rejects names outside its namespaces (every "com.apple.*" name) with
// EOPNOTSUPP; such an attribute can't exist on the file, so that is ENOATTR
// too. Code such as Security's code signing checks treats anything other
// than ENOATTR as a hard failure.
static inline int xattr_errno_linux_to_bsd(int linux_ret, const char* name)
{
	if (linux_ret == -XATTR_LINUX_ENODATA)
		return -ENOATTR;
	if (linux_ret == -XATTR_LINUX_EOPNOTSUPP && name != 0 && !xattr_name_has_linux_namespace(name))
		return -ENOATTR;
	return errno_linux_to_bsd(linux_ret);
}

#endif // DARLING_CONVERSION_XATTR_XATTR_ERRNO
