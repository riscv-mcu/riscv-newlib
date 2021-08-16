#include <machine/syscall.h>
#include "internal_syscall.h"

int
_getpid()
{
#ifdef USING_QEMU
  return syscall_errno (SYS_getpid, 0, 0, 0, 0, 0, 0, 0);
#else
/* Get process id. This is sometimes used to generate strings unlikely
   to conflict with other processes. Minimal implementation for a
   system without processes just returns 1.  */
  return 1;
#endif
}
