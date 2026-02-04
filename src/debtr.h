#ifndef _DEBTR_H
#define _DEBTR_H

#include "liburing.h"
#include <chrono>

namespace debtr {
class submission {
  io_uring_sqe *_entry;
  submission(io_uring_sqe *entry) : _entry{entry} {}
  friend class ring;

public:
  operator bool();
  void data(void *);
  void flags(unsigned int);
};

class completion {
  io_uring *_ring;
  io_uring_cqe *_entry;
  friend class ring;

  completion(io_uring *ring, io_uring_cqe *entry)
      : _ring{ring}, _entry{entry} {}

public:
  ~completion();
  operator bool();

  void *data();
  int res();
  void check();
  void check(const char *);
};

class ring {
  io_uring _ring;

public:
  ring(size_t entries);
  ~ring();

  int submit();
  int submit(size_t len);

  completion wait();
  completion wait(std::chrono::milliseconds);

  /// Sumissions

  submission nop();
  submission read(int fd, void *buf, size_t len, off_t offset);
  submission write(int fd, void *buf, size_t len, off_t offset);
  submission close(int fd);

  submission fsync(int fd, unsigned flags);

  submission socket(int domain, int type, int protocol, unsigned int flags);
  submission bind(int fd, const struct sockaddr *addr, socklen_t addr_len);
  submission connect(int fd, const struct sockaddr *addr, socklen_t addr_len);
  submission listen(int fd, int backlog);
  submission accept(int fd, struct sockaddr *addr, socklen_t *len, int flags);
};

class submission_guard {
  ring &_ring;

public:
  submission_guard(ring &ring) : _ring{ring} {}
  ~submission_guard() { _ring.submit(); }

  submission nop() { return _ring.nop(); }
  submission read(int fd, void *buf, size_t len, off_t offset) {
    return _ring.read(fd, buf, len, offset);
  }
  submission write(int fd, void *buf, size_t len, off_t offset) {
    return _ring.write(fd, buf, len, offset);
  }
  submission fsync(int fd, unsigned flags) { return _ring.fsync(fd, flags); }
  submission close(int fd) { return _ring.close(fd); }

  submission socket(int domain, int type, int protocol, unsigned int flags) {
    return _ring.socket(domain, type, protocol, flags);
  }
  submission bind(int fd, const struct sockaddr *addr, socklen_t addr_len) {
    return _ring.bind(fd, addr, addr_len);
  }
  submission connect(int fd, const struct sockaddr *addr, socklen_t addr_len) {
    return _ring.connect(fd, addr, addr_len);
  }
  submission listen(int fd, int backlog) { return _ring.listen(fd, backlog); }

  submission accept(int fd, struct sockaddr *addr, socklen_t *len, int flags) {
    return _ring.accept(fd, addr, len, flags);
  }
};
} // namespace debtr

#endif
