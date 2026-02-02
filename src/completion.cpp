#include "debtr.h"
#include <liburing.h>

debtr::completion::~completion() { io_uring_cqe_seen(_ring, _entry); }

void *debtr::completion::data() { return io_uring_cqe_get_data(_entry); }

int debtr::completion::res() { return _entry->res; }
