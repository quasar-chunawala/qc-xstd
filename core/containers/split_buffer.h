#include <cstddef>
#include <iterator>
#include <print>
#include <utility>

namespace xstd {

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
		constexpr SplitBuffer() : front_cap_{nullptr}, begin_{nullptr}, end_{nullptr}, back_cap_{nullptr} {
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

		void relocate_impl(pointer first, pointer last, pointer result) {
		}

		/**
		 * @brief Relocates the objects in the range [first, last) to the front of the buffer and then swaps
		 * first_, last_, capacity_ with begin_, end_ and back_cap_.
		 *
		 * @pre front_spare() == last_ - first_. There must be enough spare capacity in the front of the SplitBuffer.
		 *
		 * @param first
		 * @param last
		 * @param capacity
		 */
		constexpr void relocate(pointer first, pointer last, pointer capacity) {
			size_type size = std::distance(first, last);
			auto new_begin = begin_ - size;
			while (first != last) {
			}
		}

	private:
		T *front_cap_;
		T *begin_;
		T *end_;
		T *back_cap_;
	};
} // namespace xstd