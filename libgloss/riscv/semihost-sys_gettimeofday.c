/*
 * Copyright (C) 2020 Embecosm Limited
 * SPDX-License-Identifier: BSD-2-Clause
 */
#include <machine/syscall.h>
#include <sys/time.h>
#include <stdint.h>
#include "semihost_syscall.h"

/* Get the current time.  Only relatively correct.  */
int
_gettimeofday(struct timeval *tp, void *tzvp)
{
  struct timezone *tzp = (struct timezone *)tzvp;
  if (tp)
    {
      /* Ask the host for the seconds since the Unix epoch.  */
      tp->tv_sec = syscall_errno (SEMIHOST_time, 0);
      tp->tv_usec = 0;
    }

  /* Return fixed data for the timezone.  */
  if (tzp)
    {
      tzp->tz_minuteswest = 0;
      tzp->tz_dsttime = 0;
    }

  return 0;
}
