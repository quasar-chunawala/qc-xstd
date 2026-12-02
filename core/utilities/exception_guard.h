#include <utility>

/**
 * @brief
 *
 * @tparam Rollback
 */
template <typename Rollback>
struct ExceptionGuard {
	ExceptionGuard() = delete;
	ExceptionGuard(Rollback &&rollback)
	    : rollback_{std::move(rollback)},
	      complete_{false} {
	}

	ExceptionGuard(ExceptionGuard &&other) noexcept
	    : rollback_{std::move(other.rollback_)},
	      complete_{std::exchange(other.complete_, true)} {
	}

	ExceptionGuard(const ExceptionGuard &) = delete;
	ExceptionGuard &operator=(const ExceptionGuard &) = delete;
	ExceptionGuard &operator=(ExceptionGuard &&) = delete;

private:
	Rollback rollback_;
	bool complete_;
};