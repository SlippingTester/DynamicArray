#ifndef DYNAMIC_ARRAY_TEST_CLASSES_H_
#define DYNAMIC_ARRAY_TEST_CLASSES_H_

struct Movable {
	static inline int alive_count = 0;
	static inline int move_count = 0;
	int value;

	explicit Movable(int value) : value(value) {
		alive_count++;
	}

	Movable(const Movable& other) : value(other.value) {
		alive_count++;
	}

	Movable(Movable&& other) noexcept : value(other.value) {
		other.value = -1;
		alive_count++;
		move_count++;
	}

	~Movable() {
		alive_count--;
	}
};

struct Unmovable {
	int value;

	explicit Unmovable(int value) : value(value) {}
	Unmovable(const Unmovable& other) = default;
	Unmovable(Unmovable&& other) = delete;
};

#endif  // DYNAMIC_ARRAY_TEST_CLASSES_H_
