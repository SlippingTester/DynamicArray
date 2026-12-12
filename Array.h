#ifndef DYNAMIC_ARRAY_ARRAY_H_
#define DYNAMIC_ARRAY_ARRAY_H_
#include <cstdlib>
#include <cassert>
#include <climits>
#include <new>
#include <type_traits>
#include <utility>

template<typename T>
class Array final {
public:
	//Read/Write iterator
	class Iterator {
	public:
		/// <summary>
		/// Iterator constructor
		/// </summary>
		/// <param name="array">Array pointer</param>
		/// <param name="index">index of first element</param>
		/// <param name="step">1 - forward, -1 - revers</param>
		Iterator(Array* array, int index, int step);
		//Read current element value
		const T& get() const;
		// Set value in current element
		void set(const T& value);
		// Move iterator to next element, if possible
		void next();
		// Check that next element exists
		bool hasNext() const;
	private:
		//Current element index
		int index_;
		//Array pointer
		Array* array_;
		//direction of movement: =1 (forward), =-1 (revers)
		int step_;
	};

	class ConstIterator {
	public:
		/// <summary>
		/// ConstIterator constructor
		/// </summary>
		/// <param name="array">Array pointer</param>
		/// <param name="index">index of first element</param>
		/// <param name="step">1 - forward, -1 - revers</param>
		ConstIterator(const Array* array, int index, int step);
		//Read current element value
		const T& get() const;
		// Move iterator to next element, if possible
		void next();
		// Check that next element exists
		bool hasNext() const;
	private:
		//Current element index
		int index_;
		//Array pointer
		const Array* array_;
		//direction of movement: =1 (forward), =-1 (revers)
		int step_;
	};

	///Default Constructor [+]
	Array();
	
	///Constructor with define capacity [+]
	explicit Array(int capacity);
	
	//Copy constructor [+]
	Array(const Array& other);
	
	//Moving constructor [+]
	Array(Array&& other) noexcept;
	
	//Copy assignment [+]
	Array& operator=(const Array& other);
	
	//Moving assignment [+]
	Array& operator=(Array&& other) noexcept;
	
	//Destructor [+]
	~Array();
	
	//Insert element at array end [+]
	int insert(const T& value);
	
	//Insert element in array by index [+]
	int insert(int index, const T& value);
	
	//Remove element in array by index
	void remove(int index);
	
	//Get element from array by index
	const T& operator[](int index) const;
	
	//Set element from array by index
	T& operator[](int index);
	
	//Get Array size (elements count)
	int size() const;
	
	//Read/Write forward iterator
	Iterator iterator();
	
	//Read forward iterator
	ConstIterator iterator() const;
	
	//Read/Write reverse iterator
	Iterator reverseIterator();
	
	//Read reverse iterator
	ConstIterator reverseIterator() const;
private:
	//Default capacity value
	static constexpr int kDefaultCapacity = 8;
	//Index of next free element
	int size_;
	//Current array capacity
	int capacity_;
	//Data pointer
	T* data_;
	// Allocate memory, never return nullptr [+]
	static T* allocate(int capacity);
	// Destroy objects and deallocate memory [+]
	void destroyAndDeallocate() noexcept;
	// Grow array [+]
	void grow();
	// Relocate element [+]
	void relocate(T* copy_pointer, T* past_pointer);
};

template <typename T>
T* Array<T>::allocate(int capacity) {
	assert(capacity > 0);
	if (capacity <= 0) {
		std::abort();
	}
	T* data = static_cast<T*>(std::malloc(capacity * sizeof(T)));
	if (data == nullptr) {
		std::abort();
	}
	return data;
}

template <typename T>
void Array<T>::destroyAndDeallocate() noexcept {
	assert(data_ != nullptr || size_ == 0);
	for (int i = 0; i < size_; i++) {
		(data_ + i)->~T();
	}
	std::free(data_);
	size_ = 0;
	capacity_ = 0;
	data_ = nullptr;
}

template <typename T>
Array<T>::Array() : Array(kDefaultCapacity) {}

template <typename T>
Array<T>::Array(int capacity) 
	: size_(0),
	capacity_(capacity),
	data_(allocate(capacity_)) {
}

template <typename T>
Array<T>::Array(const Array& other)
	: size_(other.size_),
	capacity_(other.capacity_),
	data_(other.data_ == nullptr ? nullptr : allocate(capacity_)) {
	for (int i = 0; i < size_; i++) {
		::new (data_ + i) T(other.data_[i]);
	}
}

template <typename T>
Array<T>::Array(Array&& other) noexcept
	: size_(other.size_),
	capacity_(other.capacity_),
	data_(other.data_) {
	other.size_ = 0;
	other.capacity_ = 0;
	other.data_ = nullptr;
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& other) {
	if (&other != this) {
		destroyAndDeallocate();
		size_ = other.size_;
		capacity_ = other.capacity_;
		data_ = other.data_ == nullptr ? nullptr : allocate(capacity_);
		for (int i = 0; i < size_; i++) {
			::new (data_ + i) T(other.data_[i]);
		}
	}
	return *this;
}

template <typename T>
Array<T>& Array<T>::operator=(Array&& other) noexcept {
	if (&other != this) {
		destroyAndDeallocate();
		size_ = other.size_;
		capacity_ = other.capacity_;
		data_ = other.data_;
		other.size_ = 0;
		other.capacity_ = 0;
		other.data_ = nullptr;
	}
	return *this;
}

template <typename T>
Array<T>::~Array() {
	destroyAndDeallocate();
}

template <typename T>
void Array<T>::relocate(T* destination, T* source) {
	if constexpr (std::is_move_constructible_v<T>) {
		::new (destination) T(std::move(*source));
	} else {
		::new (destination) T(*source);
	}
	(source)->~T();
}

template <typename T>
void Array<T>::grow() {
	if (capacity_ > INT_MAX / 2) {
		std::abort();
	}
	capacity_ = capacity_ == 0 ? kDefaultCapacity : capacity_ * 2;
	T* grow_data = allocate(capacity_);
	for (int i = 0; i < size_; i++) {
		relocate(grow_data + i, data_ + i);
	}
	std::free(data_);
	data_ = grow_data;
}

template <typename T>
int Array<T>::insert(const T& value) {
	return insert(size_, value);
}

template <typename T>
int Array<T>::insert(int index, const T& value) {
	/*if (index < 0 || index > size_) {
		std::abort();
	}*/
	assert(index >= 0 && index <= size_);
	T temp_value(value);
	if (size_ >= capacity_) {
		grow();
	}
	for (int i = size_; i > index; i--) {
		relocate(data_ + i, data_ + i - 1);
	}
	::new (data_ + index) T(temp_value);
	size_++;
	return index;
}


template <typename T>
void Array<T>::remove(int index) {
	/*if (index < 0 || index >= size_) {
		std::abort();
	}*/
	assert(index >= 0 && index < size_);
	(data_+index)->~T();
	for (int i = index; (i + 1) < size_; i++) {
		relocate(data_ + i, data_ + i + 1);
	}
	size_--;
}


template <typename T>
const T& Array<T>::operator[](int index) const {
	/*if (index < 0 || index >= size_) {
		std::abort();
	}*/
	assert(index >= 0 && index < size_);
	return *(data_ + index);
}

template <typename T>
T& Array<T>::operator[](int index)
{
	/*if (index < 0 || index >= size_) {
		std::abort();
	}*/
	assert(index >= 0 && index < size_);
	return *(data_ + index);
}

template <typename T>
int Array<T>::size() const {
	return size_;
}

template <typename T>
Array<T>::Iterator::Iterator(Array* array, int index, int step)
	: index_(index),
	array_(array),
	step_(step) {

}

template <typename T>
const T& Array<T>::Iterator::get() const {
	return (*array_)[index_];
}

template <typename T>
void Array<T>::Iterator::set(const T& value) {
	(*array_)[index_] = value;
}

template <typename T>
void Array<T>::Iterator::next() {
	if (hasNext()) {
		index_ += step_;
	}
}

template <typename T>
bool Array<T>::Iterator::hasNext() const {
	if (step_ > 0)
		return index_ < (array_->size() - 1);
	return index_ > 0;
}

/*
template <typename T>
bool Array<T>::Iterator::hasNext() const {
	return index_ < (array_->size())  && index_ >= 0;
}
*/

template <typename T>
Array<T>::ConstIterator::ConstIterator(const Array* array, int index, int step)
	: index_(index),
	array_(array),
	step_(step) {

}

template <typename T>
const T& Array<T>::ConstIterator::get() const {
	return (*array_)[index_];
}

template <typename T>
void Array<T>::ConstIterator::next() {
	if (hasNext()) {
		index_ += step_;
	}
}

template <typename T>
bool Array<T>::ConstIterator::hasNext() const {
	if (step_ > 0)
		return index_ < (array_->size() - 1);
	return index_ > 0;
}

template <typename T>
typename Array<T>::Iterator Array<T>::iterator() {
	return Iterator(this, 0, 1);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::iterator() const {
	return ConstIterator(this, 0, 1);
}

template <typename T>
typename Array<T>::Iterator Array<T>::reverseIterator() {
	return Iterator(this, size_-1, -1);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::reverseIterator() const {
	return ConstIterator(this, size_ - 1, -1);
}

#endif