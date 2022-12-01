#include <optional>

/**
 * An alternative to std::optional for reference
 * data types.
 * It's mainly a class that encapsulates the checks for null pointer
 * and pointer's dereferences.
 *
 * @tparam T Should be a reference to another type: T2&.
 */
template <typename T> class OptionalRef {};

template <typename T> class OptionalRef<T &> {

private:
  T *__data;

public:
  /**
   * Construct an optional with no value inside.
   */
  OptionalRef() : __data(NULL) {}
  /**
   * Construct an optional containing the given value.
   */
  OptionalRef(T &data) : __data(&data) {}

  /**
   * Access the contained value.
   *
   * @throws std::bad_optional_access if this object contains
   * no value.
   */
  T &operator*() const {
    if (*this) {
      return *__data;
    }
    throw std::bad_optional_access();
  }

  /**
   * Returns a reference to the contained value.
   *
   * @throws std::bad_optional_access if this object contains
   * no value.
   */
  T *operator->() const {
    if (*this) {
      return __data;
    }
    throw std::bad_optional_access();
  }

  /**
   * Check whether this optional contains a value.
   */
  operator bool() const { return __data != NULL; }
};