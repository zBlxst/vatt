template <typename T> class OptionalRef {};

template <typename T> class OptionalRef<T &> {

private:
  T *__data;

public:
  OptionalRef() : __data(NULL) {}
  OptionalRef(T &data) : __data(&data) {}

  T &operator*() const { return *__data; }
  T *operator->() const { return __data; }
  operator bool() const { return __data != NULL; }
};