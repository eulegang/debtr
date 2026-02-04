#include "debtr.h"
#include <chrono>
#include <cstring>
#include <ctime>
#include <liburing.h>
#include <system_error>

debtr::ring::ring(size_t entries) { io_uring_queue_init(entries, &_ring, 0); }

debtr::ring::~ring() { io_uring_queue_exit(&_ring); }

int debtr::ring::submit() { return io_uring_submit(&_ring); }
int debtr::ring::submit(size_t len) {
  return io_uring_submit_and_wait(&_ring, len);
}

debtr::completion debtr::ring::wait() {
  io_uring_cqe *entry;
  int res = io_uring_wait_cqe(&_ring, &entry);

  if (res == -ETIME || res == -EINTR) {
    return debtr::completion(&_ring, NULL);
  }

  if (res < 0) {
    throw std::system_error(-res, std::system_category(), strerror(-res));
  }

  debtr::completion comp(&_ring, entry);
  return comp;
}

debtr::completion debtr::ring::wait(std::chrono::milliseconds msec) {
  __kernel_timespec ts;
  ts.tv_sec = msec.count() / 1000;
  ts.tv_nsec = (msec.count() % 1000) * 1000000;

  io_uring_cqe *entry;
  int res = io_uring_wait_cqe_timeout(&_ring, &entry, &ts);

  if (res == -ETIME || res == -EINTR) {
    return debtr::completion(&_ring, NULL);
  }

  if (res < 0) {
    throw std::system_error(-res, std::system_category(), strerror(-res));
  }

  debtr::completion comp(&_ring, entry);
  return comp;
}

debtr::submission debtr::ring::nop() {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_nop(entry);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::read(int fd, void *buf, size_t len,
                                    off_t offset) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_read(entry, fd, buf, len, offset);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::write(int fd, void *buf, size_t len,
                                     off_t offset) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_write(entry, fd, buf, len, offset);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::fsync(int fd, unsigned flags) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_fsync(entry, fd, flags);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::close(int fd) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_close(entry, fd);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::socket(int domain, int type, int protocol,
                                      unsigned int flags) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_socket(entry, domain, type, protocol, flags);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::bind(int fd, const struct sockaddr *addr,
                                    socklen_t addr_len) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_bind(entry, fd, addr, addr_len);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::connect(int fd, const struct sockaddr *addr,
                                       socklen_t addr_len) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_connect(entry, fd, addr, addr_len);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::listen(int fd, int backlog) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_listen(entry, fd, backlog);
  submission sub(entry);
  return sub;
}

debtr::submission debtr::ring::accept(int fd, struct sockaddr *addr,
                                      socklen_t *len, int flags) {
  io_uring_sqe *entry = io_uring_get_sqe(&_ring);
  if (entry)
    io_uring_prep_accept(entry, fd, addr, len, flags);
  submission sub(entry);
  return sub;
}
