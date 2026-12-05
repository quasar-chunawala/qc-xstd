#include <concepts>
#include <cstddef>
#include <cstring>
#include <iterator>
#include <memory>
#include <print>
#include <type_traits>
#include <utility>

#include <core/utilities/contract_assert.h>
#include <core/utilities/exception_guard.h>

// Godbolt: https://compiler-explorer.com/z/vjKh4WP1E

namespace xstd {
	template <typename InputIter, typename OutputIter>
	OutputIter uninitialized_move_if_no_except(InputIter first, InputIter last, OutputIter out) noexcept(
	    std::is_nothrow_move_constructible_v<std::iter_value_t<InputIter>> ||
	    std::is_nothrow_copy_constructible_v<std::iter_value_t<InputIter>>) {
		return uninitialized_copy(std::make_move_iterator(first), std::make_move_iterator(last), out);
	}

	template <typename InputIter, typename OutputIter>
	OutputIter uninitialized_copy(InputIter first, InputIter last, OutputIter out) {
		auto old_out = out;
		auto guard = ExceptionGuard([&]() {
			for (auto it{out}; it >= old_out; --it) {
				out--;
				std::destroy_at(out);
			}
		});

		for (auto it{first}; it != last; ++it) {
			std::construct_at(out, *it);
			++out;
		}
		guard.complete();
		return out;
	}

	/**
	 * @brief A SplitBuffer is a contiguous array data structure. It may hold spare capacity at both ends of the
	 * sequence. This allow a SplitBuffer to grow both the front and the back without relocating its contents until
	 * it runs out of room.
	 *
	 * The sequence is stored as a contigous chunk of memory delimited by the following pointers (`o` denotes the
	 * uninitialized memory and `x` denotes a valid object.)
	 *
	 *     |oooooooooooooooooooxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxoooooooooooooooooooooooo|
	 *      ^                  ^                                    ^                       ^
	 *    front_cap_        begin_                                 end_                 back_cap_
	 *
	 *
	 * The range [front_cap, begin) contains the uninitialized memory. It is referred to as the front spare capacity.
	 * The range [begin, end) contains the valid objects. It is referred to as the valid range.
	 * The range [end, back_cap) contains uninitialized memory. It is referred to as the back spare capacity.

	 * @tparam T
	 */
	template <typename T>
	struct SplitBuffer {
		using value_type = T;
		using reference = T &;
		using const_reference = const T &;
		using size_type = std::size_t;
		using difference_type = std::ptrdiff_t;
		using pointer = T *;
		using const_pointer = const T *;
		using iterator = pointer;
		using const_iterator = const_pointer;

		[[nodiscard]] constexpr pointer front_cap() {
			return front_cap_;
		}

		[[nodiscard]] constexpr const_pointer front_cap() const {
			return front_cap_;
		}

		[[nodiscard]] constexpr pointer back_cap() {
			return back_cap_;
		}

		[[nodiscard]] constexpr const_pointer back_cap() const {
			return back_cap_;
		}

		[[nodiscard]] constexpr size_type front_spare() const {
			return std::distance(front_cap_, begin_);
		}

		[[nodiscard]] constexpr size_type back_spare() const {
			return std::distance(end_, back_cap_);
		}

		[[nodiscard]] constexpr pointer begin() {
			return begin_;
		}

		[[nodiscard]] constexpr const_pointer begin() const {
			return begin_;
		}

		[[nodiscard]] constexpr pointer end() {
			return end_;
		}

		[[nodiscard]] constexpr const_pointer end() const {
			return end_;
		}

		[[nodiscard]] constexpr size_type size() const {
			return std::distance(begin_, end_);
		}

		[[nodiscard]] constexpr bool empty() const {
			return size() == 0;
		}

		[[nodiscard]] constexpr size_type capacity() const {
			return std::distance(front_cap_, back_cap_);
		}

		constexpr void set_data(pointer new_begin) {
			begin_ = new_begin;
		}

		constexpr void set_valid_range(pointer begin, pointer end) {
			begin_ = begin;
			end_ = end;
		}

		constexpr void set_valid_range(pointer begin, size_type size) {
			begin_ = begin;
			end_ = begin_ + size;
		}

		constexpr void set_sentinel(pointer end) {
			end_ = end;
		}

		constexpr void set_sentinel(size_type size) {
			end_ = begin_ + size;
		}

		constexpr void reset() {
			front_cap_ = nullptr;
			begin_ = nullptr;
			end_ = nullptr;
			back_cap_ = nullptr;
		}

		constexpr friend void swap(SplitBuffer &lhs, SplitBuffer &rhs) {
			std::swap(lhs.front_cap_, rhs.front_cap_);
			std::swap(lhs.begin_, rhs.begin_);
			std::swap(lhs.end_, rhs.end_);
			std::swap(lhs.back_cap_, rhs.back_cap_);
		}

		constexpr void swap(SplitBuffer &other) {
			this->swap(other);
		}

		/**
		 * @brief Default constructor
		 *
		 */
		constexpr SplitBuffer()
		    : front_cap_{nullptr},
		      begin_{nullptr},
		      end_{nullptr},
		      back_cap_{nullptr} {
		}

		constexpr SplitBuffer(size_type capacity, size_type start) {
			if (capacity > 0) {
				std::byte *raw_mem = static_cast<std::byte *>(operator new(sizeof(T) * capacity));
				front_cap_ = raw_mem;
				begin_ = front_cap_ + start;
				end_ = begin_ + 1;
				back_cap_ = front_cap_ + capacity;
			}
		}

		constexpr SplitBuffer(const SplitBuffer &) = delete;
		constexpr SplitBuffer(SplitBuffer &&) = delete;
		constexpr SplitBuffer &operator=(SplitBuffer &&) = delete;

		/**
		 * @brief relocate_impl relocates the objects in [first,last) into result.
		 *
		 * @details Relocation means that the results are placed into result, as if by move-construct and destroy,
		 * except that the move constructor and destructor may never be called if they are known to be equivalent to a
		 * memcpy.The function provides strong exception safety guarantee, and requires T be no_throw_move_constructible
		 * or copy_constructible.
		 *
		 * @pre Precondition: result doesn't contain any objects and [first,last) contains objects.
		 * @post Postcondition: result contains objects from [first,last) and [first,last) doesn't contain any objects.
		 * @param first
		 * @param last
		 * @param result
		 */
		template <typename ContigousIterator>
		constexpr void relocate_impl(std::contiguous_iterator<ContigousIterator> first,
		                             std::contiguous_iterator<ContigousIterator> last,
		                             std::contiguous_iterator<ContigousIterator> result) {
			static_assert(std::is_nothrow_move_constructible_v<T> || std::is_copy_constructible_v<T>,
			              "T must be nothrow move constructible or copy constructible");
			if constexpr (!std::is_trivially_move_constructible_v<T> || !std::is_trivially_destructible_v<T>) {
				auto destruct_first = first;
				auto guard = ExceptionGuard([&]() {
					for (auto it{destruct_first}; it != first; ++it) {
						std::destroy_at(it);
					}
				});
				while (first != last) {
					std::construct_at(first, *result);
				}
				guard.complete();
			} else {
				std::memcpy(result, first, std::distance(first, last) * sizeof(T));
			}
		}

		/**
		 * @brief Relocates the objects in the range [first, last) to the front of the buffer and then swaps
		 * first_, last_, capacity_ with begin_, end_ and back_cap_.
		 *
		 * @pre Precondition: front_spare() == last_ - first_. There must be enough spare capacity in the front of the
		 * SplitBuffer.
		 *
		 * @param first
		 * @param last
		 * @param capacity
		 */
		constexpr void relocate(pointer first, pointer last, pointer capacity) {
			size_type size = std::distance(first, last);
			auto new_begin = begin_ - size;
			relocate_impl(first, last, new_begin);
			begin_ = first;
			end_ = last;
			back_cap_ = capacity;
		}

		/**
		 * @brief Construct a T element in place at end() from a pack of arguments
		 *
		 * @details
		 * @tparam Args
		 * @param args
		 * @return requires constexpr
		 */
		template <typename... Args>
		requires std::is_constructible_v<T, Args...>
		constexpr void construct_at_end(Args &&...args) {
			std::construct_at(end(), std::forward<Args>(args)...);
			++end_;
		}

		constexpr void destruct_at_end() {
			end_--;
			std::destroy_at(end_);
		}

		constexpr void destruct_at_begin() {
			std::destroy_at(begin_);
			++begin_;
		}

		constexpr void copy_to_end(const SplitBuffer &other) {
			auto const new_end = uninitialized_copy(other.begin(), other.end(), end());
			end_ = new_end;
		}

		constexpr void move_to_end(SplitBuffer &&other) {
			auto const new_end = uninitialized_move_if_no_except(other.begin(), other.end(), end());
			end_ = new_end;
		}

		constexpr void clear() {
			for (auto it{end()}; it != begin(); --it) {
				destruct_at_end();
			}
		}

		constexpr void deallocate_storage() {
			operator delete(front_cap_);
			reset();
		}

		constexpr ~SplitBuffer() {
			if (size() > 0) {
				clear();
			}
			deallocate_storage();
		}

	private:
		pointer front_cap_;
		pointer begin_;
		pointer end_;
		pointer back_cap_;
	};

	template <typename T>
	struct vector {
		using value_type = T;
		using reference = T &;
		using const_reference = const T &;
		using size_type = std::size_t;
		using difference_type = std::ptrdiff_t;
		using pointer = T *;
		using const_pointer = const T *;
		using iterator = pointer;
		using const_iterator = const_pointer;

	public:
		constexpr vector() = default;
		constexpr vector(size_type n)
		    : split_buffer_(n, 0) {
		}

		constexpr vector(size_type n, const_reference value)
		    : split_buffer_(n, 0) {
			auto guard = ExceptionGuard([this]() { this->destroy_vector(); });
			for (auto i{0uz}; i < n; ++i) {
				split_buffer_.construct_at_end(value);
			}
			guard.complete();
		}

		template <typename InputIterator>
		constexpr vector(InputIterator first, InputIterator last) {
		}

		void clear() {
			split_buffer_.clear();
		}

		void reset() {
			split_buffer_.reset();
		}

		size_type size() {
			return split_buffer_.size();
		}

		void destroy_vector() {
			if (size() > 0) {
				clear();
			}
			split_buffer_.deallocate_storage();
		}

	private:
		SplitBuffer<T> split_buffer_;
	};
} // namespace xstd