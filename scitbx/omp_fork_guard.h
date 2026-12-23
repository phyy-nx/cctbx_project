#ifndef SCITBX_OMP_FORK_GUARD_H
#define SCITBX_OMP_FORK_GUARD_H

/* exp48: GNU OpenMP is not fork-safe. Once a process has run a parallel
 * region, a child made by fork() (Python multiprocessing) hangs in its first
 * parallel region. Code calls omp_fork_safe() before a parallel region and
 * runs serially when it returns false.
 *
 * The owner is recorded in the environment, which every shared library of
 * the process sees and a forked child inherits: the first process to use
 * OpenMP stores its pid; a process whose pid differs from the stored one is
 * a fork of a process that may have started the thread pool.
 */

#include <cstdio>
#include <cstdlib>
#include <unistd.h>

namespace scitbx {

  inline bool omp_fork_safe() {
#if defined(_OPENMP)
    static const char* name = "SCITBX_OMP_OWNER_PID";
    long pid = (long)getpid();
    const char* owner = std::getenv(name);
    if (owner == 0) {
      char buf[32];
      std::snprintf(buf, sizeof(buf), "%ld", pid);
      setenv(name, buf, 0);
      owner = std::getenv(name);
    }
    return owner != 0 && std::atol(owner) == pid;
#else
    return false;
#endif
  }

}  // namespace scitbx

#endif
