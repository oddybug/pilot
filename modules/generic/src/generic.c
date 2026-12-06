#include "generic.h"

#include "log.h"

#include <errno.h>
#include <malloc.h>

void *gen_malloc(size_t size) {
  void *res = malloc(size);

  if (!res) {
    ERROR("Failed to malloc (errno: %d)\n", errno);
  }

  return res;
};
