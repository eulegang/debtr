#include "debtr.h"
#include <liburing.h>
#include <system_error>

debtr::completion::~completion() { io_uring_cqe_seen(_ring, _entry); }

void *debtr::completion::data() { return io_uring_cqe_get_data(_entry); }

int debtr::completion::res() { return _entry->res; }

void debtr::completion::check() {
  if (_entry->res < 0) {
    throw std::system_error(-_entry->res, std::system_category(), "io_uring");
  }
}

void debtr::completion::check(const char *msg) {
  if (_entry->res < 0) {
    throw std::system_error(-_entry->res, std::system_category(), msg);
  }
}

debtr::completion::operator bool() { return _entry != NULL; }
