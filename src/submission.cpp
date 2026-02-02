#include "debtr.h"

debtr::submission::operator bool() { return _entry != NULL; }

void debtr::submission::data(void *data) {
  io_uring_sqe_set_data(_entry, data);
}

void debtr::submission::flags(unsigned int flags) {
  io_uring_sqe_set_flags(_entry, flags);
}
