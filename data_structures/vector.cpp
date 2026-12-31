/**
 * @file
 * @brief Basic implementation of a dynamic array
 * ([Vector](https://en.cppreference.com/cpp/container/vector)) with core
 * methods.
 * @details
 * Vector implemented using smart pointers (`std::unique_ptr`),
 * automatically reallocating memory when the buffer reaches \f$capacity =
 * size\f$.
 * see [Dynamic Array](https://en.wikipedia.org/wiki/Dynamic_array) for info.
 *
 * ### Time Complexity
 *
 * | Operation        	| Time Complexity 	|
 * |------------------	|-----------------	|
 * | Random Access    	| \f$ O(1)\f$     	|
 * | Push (amortized) 	| \f$ O(1)\f$     	|
 * | Reallocation     	| \f$ O(n)\f$     	|
 * | Pop              	| \f$O(1)\f$      	|
 *
 * #### Reallocation
 * Reallocation occurs once size becomes equal to capacity

 * consider the following example;
 * ```cpp
 * data_structures::Vector<int> v1 = {1, 2};
 * ```
 * ##### diagram
 * @dot
 * digraph {
 *      internal_array -> memory:f0
 *      memory [
 *          shape="record",
 *          label="<f0> 1 | 2",
 *          color=aqua,
 *          fillcolor=lightblue,
 *          style=filled
 *      ];
 * }
 * @enddot
 *
 * When a new element is inserted into the vector
 * ```cpp
 * v1.push_back(3);
 * ```
 * this calls data_structures::Vector::reallocate().
 *
 * When reallocate is called, The memory is allocated with the
 * size with the given formula.
 *
 * \f[
 * \text{new_capacity} = \text{capacity} \times
 * \text{DEFAULT_FACTOR}
 * \f]
 *
 * see #DEFAULT_FACTOR and data_structures::Vector::capacity
 *
 * substituting our values,
 *  \f[ \text{new_capacity} =  2 \times 2 = 4 \f]
 * ##### diagram
 * @dot
 * digraph {
 *      internal_array -> memory:f0
 *      memory [
 *          shape="record",
 *          label="<f0> 1 | 2 | 3 | ",
 *          color=aqua,
 *          fillcolor=lightblue,
 *          style=filled
 *      ];
 * }
 * @enddot
 *
 * The old internal array values are moved to the new memory location
 * and the old allocated memory is freed.
 * In our case we got memory for another integer for free,
 * This way the time complexity for allocating memory is amortized (spread out)
 * in the course of allocating elements, decreasing the overall time required
 * to insert an element. See
 * [Amortized Analysis](https://en.wikipedia.org/wiki/Amortized_analysis)
 * for more information
 *
 * @see list_array.cpp for an implementation using statically allocated array
 * @author [VildanWW](https://github.com/VildanWW)
 */
#include <cassert>           // For assert
#include <cstddef>           // For std::size_t
#include <initializer_list>  // For std::initializer_list
#include <iostream>          // For IO operation
#include <memory>            // For std::unique_ptr
#include <stdexcept>         // For std::out_of_range
#include <string>            // For std::string
#include <utility>           // For std::move

/**
 * @brief Initial capacity of the vector.
 */
constexpr std::size_t DEFAULT_CAPACITY = 1;
/**
 * @brief The growth factor of the vector.
 * @details The size of the vector is doubled every reallocation if value is 2.
 */
constexpr std::size_t DEFAULT_FACTOR = 2;

/**
 * @namespace data_structures
 * @brief Algorithms and Data Structures
 */
namespace data_structures {

/**
 * @namespace detail
 * @brief Internal implementation details
 */
namespace detail {

/**
 * @class Iterator
 * @brief Implementation class of Iterator for Vector
 * @tparam T The type of elements pointed to by the iterator
 */
template <typename T>
class Iterator {
 private:
    T* ptr_by_the_element =
        nullptr;  ///< Pointer to the current element in the vector
 public:
    /**
     * @brief Default constructor
     */
    Iterator() = default;

    /**
     * @brief Constructor
     * @param ptr_by_the_element Pointer to the current element in the vector
     */
    explicit Iterator(T* ptr_by_the_element)
        : ptr_by_the_element(ptr_by_the_element) {}

    /**
     * @brief Prefix increment operator
     * @return Reference to the incremented iterator
     */
    Iterator& operator++() noexcept {
        ++ptr_by_the_element;
        return *this;
    }

    /**
     * @brief Postfix increment operator (dummy int parameter distinguishes it
     * from prefix)
     * @return Copy to the iterator
     */
    Iterator operator++(int) noexcept {
        Iterator copy_object = *this;
        ptr_by_the_element++;  // You can use and postfix, p.s it doesn’t matter

        return copy_object;
    }

    /**
     * @brief Prefix decrement operator
     * @return Reference to the decremented iterator
     */
    Iterator& operator--() noexcept {
        --ptr_by_the_element;
        return *this;
    }

    /**
     * @brief Postfix decrement operator (dummy int parameter distinguishes it
     * from prefix)
     * @return Copy to the iterator
     */
    Iterator operator--(int) noexcept {
        Iterator copy_object = *this;
        ptr_by_the_element--;  // You can use and postfix, p.s it doesn’t matter

        return copy_object;
    }

    /**
     * @brief Dereference operator
     * @return Reference to the element in the iterator
     */
    [[nodiscard]] T& operator*() const noexcept { return *ptr_by_the_element; }

    /**
     * @brief -> operator
     * @return Pointer to the element in the iterator
     */
    [[nodiscard]] T* operator->() const noexcept { return ptr_by_the_element; }
};
}  // namespace detail

/**
 * @class Vector
 * @brief Dynamic array implementation similar to std::vector
 * @tparam T The type of elements stored in the vector
 */
template <typename T>
class Vector {
 private:
    // NOLINTBEGIN(*-avoid-c-arrays)
    std::unique_ptr<T[]> internal_array =
        nullptr;  ///< Smart pointer to internal array

    std::size_t size = 0;  ///< Current number of elements

    std::size_t capacity = 0;  ///< Current allocated capacity

    /**
     * @brief  Reallocates memory when load threshold is reached
     */
    void reallocate() {
        if (capacity != size) {
            return;
        }

        std::size_t new_capacity =
            (capacity == 0) ? DEFAULT_CAPACITY : capacity * DEFAULT_FACTOR;

        std::unique_ptr<T[]> new_internal_array =
            std::make_unique<T[]>(new_capacity);

        for (std::size_t ind = 0; ind < size; ind++) {
            new_internal_array[ind] = std::move(internal_array[ind]);
        }

        internal_array = std::move(new_internal_array);

        capacity = new_capacity;
    }

 public:
    /**
     * @brief Creates an empty vector with #DEFAULT_CAPACITY
     */
    Vector()
        : internal_array(std::make_unique<T[]>(DEFAULT_CAPACITY)),
          capacity(DEFAULT_CAPACITY) {}

    /**
     * @brief Constructor
     * @param size initial capacity of the vector
     */
    explicit Vector(const std::size_t size) : size(size), capacity(size) {
        if (size == 0) {
            return;
        }

        internal_array = std::make_unique<T[]>(size);
    }

    /**
     * @brief Constructor
     * @param init_list list of elements of construct the vector with
     */
    Vector(std::initializer_list<T> init_list)
        : size(init_list.size()), capacity(init_list.size()) {
        if (init_list.size() == 0) {
            return;
        }

        internal_array = std::make_unique<T[]>(init_list.size());

        std::size_t ind = 0;
        for (const auto& element : init_list) {
            internal_array[ind] = element;
            ind++;
        }
    }

    /**
     * @brief Copy constructor
     * @param other The Vector object to copy from
     */
    Vector(const Vector& other) : size(other.size), capacity(other.capacity) {
        if (capacity == 0) {
            return;
        }

        internal_array = std::make_unique<T[]>(other.capacity);
        for (std::size_t ind = 0; ind < size; ind++) {
            internal_array[ind] = other.internal_array[ind];
        }
    }

    /**
     * @brief Copy assignment operator
     * @param other is the Vector object to copy from
     * @return Vector& reference to the newly copied vector
     */
    Vector& operator=(const Vector& other) {
        if (this == &other) {
            return *this;
        }

        if (other.capacity > 0) {
            internal_array = std::make_unique<T[]>(other.capacity);
            // NOLINTEND(*-avoid-c-arrays)
            for (std::size_t ind = 0; ind < other.size; ind++) {
                internal_array[ind] = other.internal_array[ind];
            }
        } else {
            internal_array = nullptr;
        }

        size = other.size;
        capacity = other.capacity;

        return *this;
    }

    /**
     * @brief Move constructor
     * @param other is the Vector object (rvalue) to move from
     */
    Vector(Vector&& other) noexcept
        : internal_array(std::move(other.internal_array)),
          size(other.size),
          capacity(other.capacity) {
        other.size = 0;
        other.capacity = 0;
    }

    /**
     * @brief Move assignment operator
     * @param other is the Vector object (rvalue) to move from
     * @return the *this object
     */
    Vector& operator=(Vector&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        internal_array = std::move(other.internal_array);
        size = other.size;
        capacity = other.capacity;

        other.size = 0;
        other.capacity = 0;

        return *this;
    }

    /**
     * @brief Default destructor
     */
    ~Vector() = default;

    /**
     * @brief Add element at the end of Vector
     * @param value element to add to the array
     */
    void push_back(const T& value) {
        reallocate();

        internal_array[size++] = value;
    }

    /**
     * @brief Add element at the end of Vector
     * @param value element to add to the array
     */
    void push_back(T&& value) {
        reallocate();

        internal_array[size++] = std::move(value);
    }

    /**
     * @brief Delete element at the end of Vector
     */
    void pop_back() {
        if (size == 0) {
            return;
        }

        internal_array[--size] = T{};
    }

    /**
     * @brief Remove all elements from the vector
     */
    void clear() {
        for (std::size_t ind = 0; ind < size; ind++) {
            internal_array[ind] = T{};
        }

        size = 0;
    }

    /**
     * @brief Check if Vector is empty
     * @returns true if vector is empty (size is 0)
     * @returns false if vector is not empty (size > 0)
     */
    [[nodiscard]] bool empty() const noexcept { return size == 0; }

    /**
     * @brief Access element by index
     * @param ind is index for internal_array
     * @return reference to the value from internal_array
     */
    [[nodiscard]] T& operator[](const std::size_t ind) {
        return internal_array[ind];
    }

    /**
     * @brief Access element by index
     * @param ind is index for internal_array
     * @return const reference to the value from internal_array
     */
    [[nodiscard]] const T& operator[](const std::size_t ind) const {
        return internal_array[ind];
    }

    /**
     * @brief Access element by index
     * @param ind is index for internal_array
     * @return reference to the value from internal_array
     */
    [[nodiscard]] T& at(const std::size_t ind) {
        if (ind >= size) {
            throw std::out_of_range("Index out of range");
        }

        return internal_array[ind];
    }

    /**
     * @brief Access element by index
     * @param ind is index for internal_array
     * @return const reference to the value from internal_array
     */
    [[nodiscard]] const T& at(const std::size_t ind) const {
        if (ind >= size) {
            throw std::out_of_range("Index out of range");
        }

        return internal_array[ind];
    }

    /**
     * @brief Return current size
     * @return size is count elements in the internal_array
     */
    [[nodiscard]] std::size_t get_size() const noexcept { return size; }

    /**
     * @brief Return current capacity
     * @return capacity is capacity in the internal_array
     */
    [[nodiscard]] std::size_t get_capacity() const noexcept { return capacity; }

    /**
     * @brief Reference to the first element
     * @return reference to the first element of the Vector
     */
    [[nodiscard]] T& front() {
        if (size == 0) {
            throw std::out_of_range("Vector is empty!");
        }

        return internal_array[0];
    }

    /**
     * @brief Const reference to the first element
     * @return const reference to the first element of the Vector
     */
    [[nodiscard]] const T& front() const {
        if (size == 0) {
            throw std::out_of_range("Vector is empty!");
        }

        return internal_array[0];
    }

    /**
     * @brief Pointer to internal_array
     * @return pointer to the internal array of the Vector
     */
    [[nodiscard]] T* data() noexcept { return internal_array.get(); }

    /**
     * @brief Pointer to internal_array
     * @return pointer to the const internal array of the Vector
     */
    [[nodiscard]] const T* data() const noexcept {
        return internal_array.get();
    }

    /**
     * @brief Reference to the last element
     * @return reference to the last element of the Vector
     */
    [[nodiscard]] T& back() {
        if (size == 0) {
            throw std::out_of_range("Vector is empty!");
        }
        return internal_array[size - 1];
    }

    /**
     * @brief const reference to the last element
     * @return const reference to the last element of the Vector
     */
    [[nodiscard]] const T& back() const {
        if (size == 0) {
            throw std::out_of_range("Vector is empty!");
        }
        return internal_array[size - 1];
    }
};
}  // namespace data_structures

/// @cond TEST

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test_vector_int() {
    data_structures::Vector<int> v1(1'000'000);

    assert(v1.get_capacity() == 1'000'000);
    assert(v1.get_size() == 1'000'000);
    assert(v1.empty() == false);

    v1.clear();

    assert(v1.get_capacity() == 1'000'000);
    assert(v1.get_size() == 0);
    assert(v1.empty() == true);

    v1.pop_back();
    v1.pop_back();

    v1.push_back(123);
    v1.push_back(-123);

    assert(v1.get_size() == 2);

    v1.pop_back();

    assert(v1.get_size() == 1);

    v1.pop_back();

    assert(v1.get_size() == 0);

    data_structures::Vector<int> v2{};

    for (int ind = 0; ind < 10'000'000; ind++) {
        v1.push_back(ind / 10);
        v2.push_back(ind / 10);
    }

    assert(v1.get_size() == v2.get_size());

    for (int ind = 0; ind < 10'000'000; ind++) {
        assert(v1[ind] == v2[ind]);
    }

    v2.pop_back();

    v1 = v1 = v2;

    v2[0] = v2[1] = v2[v2.get_size() - 1] = -999;

    assert(v1[0] != v2[0]);
    assert(v1[1] != v2[1]);
    assert(v1[v1.get_size() - 1] != v2[v2.get_size() - 1]);

    data_structures::Vector<int> v_copy{v1};
    assert(v_copy.get_size() == v1.get_size());
    assert(v_copy[0] == v1[0]);

    data_structures::Vector<int> v6{300, 200, 100, 500};

    // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
    data_structures::Vector<int> v7 = v6;

    assert(v6.get_size() == v7.get_size());

    for (int ind = 0; ind < v6.get_size(); ind++) {
        assert(v6[ind] == v7[ind]);
    }

    assert(v7.front() == 300);

    v7.clear();

    try {
        v7.front();
        assert(false);
    } catch (const std::out_of_range& ex) {
        std::cout << ex.what() << '\n';
    }

    v7.push_back(1'000'000);
    assert(v7.front() == 1'000'000);

    assert(v7.data() != nullptr);

    v7.clear();

    assert(v7.data() != nullptr);

    v6 = std::move(v7);

    assert(v7.data() == nullptr);

    v7.push_back(-111);

    assert(v7.data() != nullptr);

    const data_structures::Vector<int> v8{1, 3, 5, 7};

    assert(v8.front() == 1);
    assert(v8.back() == 7);
    assert(v8.data() != nullptr);

    data_structures::Vector<int> v9;
    assert(v9.data() != nullptr);
    try {
        v9.front();
        assert(false);
    } catch (const std::out_of_range& ex) {
        std::cout << ex.what() << '\n';
    }

    try {
        v9.back();
        assert(false);
    } catch (const std::out_of_range& ex) {
        std::cout << ex.what() << '\n';
    }
}

/**
 * @brief Self-test implementations
 */
static void test_vector_string() {
    data_structures::Vector<std::string> v3{};
    std::string str = "hello";
    v3.push_back(str);
    v3.push_back("world");
    assert(v3.get_size() == 2);
    assert(v3[0] == "hello");
    assert(v3[1] == "world");

    data_structures::Vector<std::string> v4 = std::move(v3);
    assert(v4.get_size() == 2);
    assert(v4[0] == "hello");
    assert(v4[1] == "world");
    assert(v3.get_size() == 0);
    assert(v3.get_capacity() == 0);

    data_structures::Vector<std::string> v5;
    v5 = std::move(v4);
    assert(v5.get_size() == 2);
    assert(v5[0] == "hello");
    assert(v5[1] == "world");
    assert(v4.get_size() == 0);
    assert(v4.get_capacity() == 0);

    data_structures::Vector<std::string> v6{"hi", "word", "line", "go"};

    // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
    data_structures::Vector<std::string> v7 = v6;

    assert(v6.get_size() == v7.get_size());

    for (int ind = 0; ind < v6.get_size(); ind++) {
        assert(v6[ind] == v7[ind]);
    }

    try {
        v7.at(-1000);
        assert(false);
    } catch (const std::out_of_range& ex) {
        std::cout << ex.what() << '\n';
    }

    assert(v7.back() == "go");
    v7.back() = "1111111111111111111";
    assert(v7.back() != "go");
    assert(v7.back() == "1111111111111111111");
}

/**
 * @brief Self-test implementations
 */
static void test_vector_point() {
    struct Point {
        double x = 0.0, y = 0.0, z = 0.0;

        Point() = default;
        Point(double x, double y, double z) : x(x), y(y), z(z) {}
    };

    data_structures::Vector<Point> v6{10};

    Point p1(1, 2, 3);
    Point p2(-10.0, 0, 23.3333);
    v6.push_back(p1);
    v6.push_back(p2);

    assert(p1.x != v6[2].x && p1.y != v6[2].y && p1.z != v6[2].z);
    assert(p1.x == v6[10].x && p1.y == v6[10].y && p1.z == v6[10].z);
    assert(p2.x == v6[11].x && p2.y == v6[11].y && p2.z == v6[11].z);

    v6.pop_back();
    assert(v6.get_size() == 11);
    v6.clear();
    assert(v6.empty());

    Point p3(22, 33, 44);
    Point p4(-111, 2424, 242424);

    data_structures::Vector<Point> v7{p1, p2, p3, p4};
    data_structures::Vector<Point> v8({p1, p2, p3, p4});
    data_structures::Vector<Point> v9{{p1, p2, p3, p4}};
    data_structures::Vector<Point> v10 = {p1, p2, p3, p4};

    assert(v7.get_size() == 4);
    assert(v7.get_size() == v8.get_size() && v8.get_size() == v9.get_size() &&
           v9.get_size() == v10.get_size());

    for (std::size_t ind = 0; ind < v7.get_size(); ind++) {
        assert(v7[ind].x == v8[ind].x && v8[ind].x == v9[ind].x &&
               v9[ind].x == v10[ind].x);
        assert(v7[ind].y == v8[ind].y && v8[ind].y == v9[ind].y &&
               v9[ind].y == v10[ind].y);
        assert(v7[ind].z == v8[ind].z && v8[ind].z == v9[ind].z &&
               v9[ind].z == v10[ind].z);

        assert(v7.at(ind).x == v8.at(ind).x && v8.at(ind).x == v9.at(ind).x &&
               v9.at(ind).x == v10.at(ind).x);
        assert(v7.at(ind).y == v8.at(ind).y && v8.at(ind).y == v9.at(ind).y &&
               v9.at(ind).y == v10.at(ind).y);
        assert(v7.at(ind).z == v8.at(ind).z && v8.at(ind).z == v9.at(ind).z &&
               v9.at(ind).z == v10.at(ind).z);
    }

    v7.pop_back();
    v8.pop_back();
    v9.pop_back();
    v10.pop_back();

    assert(v7.get_size() == 3);
    assert(v7.get_size() == v8.get_size() && v8.get_size() == v9.get_size() &&
           v9.get_size() == v10.get_size());

    for (std::size_t ind = 0; ind < v7.get_size(); ind++) {
        assert(v7[ind].x == v8[ind].x && v8[ind].x == v9[ind].x &&
               v9[ind].x == v10[ind].x);
        assert(v7[ind].y == v8[ind].y && v8[ind].y == v9[ind].y &&
               v9[ind].y == v10[ind].y);
        assert(v7[ind].z == v8[ind].z && v8[ind].z == v9[ind].z &&
               v9[ind].z == v10[ind].z);

        assert(v7.at(ind).x == v8.at(ind).x && v8.at(ind).x == v9.at(ind).x &&
               v9.at(ind).x == v10.at(ind).x);
        assert(v7.at(ind).y == v8.at(ind).y && v8.at(ind).y == v9.at(ind).y &&
               v9.at(ind).y == v10.at(ind).y);
        assert(v7.at(ind).z == v8.at(ind).z && v8.at(ind).z == v9.at(ind).z &&
               v9.at(ind).z == v10.at(ind).z);
    }

    try {
        v10.at(v10.get_size());
        assert(false);
    } catch (const std::out_of_range& ex) {
        std::cout << ex.what() << '\n';
    }
}

/**
 * @brief Self-test implementations
 */
static void test_iterator_int() {
    // NOLINTNEXTLINE(*-avoid-c-arrays)
    int a1[] = {1, 2, 3, 4, 5};

    data_structures::detail::Iterator<int> it1(a1);

    for (int ind : a1) {
        int value = ind;

        *it1++ = value * 100;

        assert(ind == value * 100);
    }
}

/**
 * @brief Self-test implementations
 */
static void test_iterator_string() {
    data_structures::Vector<std::string> v1{"22", "33", "44", "55", "66"};

    data_structures::Vector<std::string> v2 = v1;

    data_structures::detail::Iterator<std::string> it1(v1.data() +
                                                       v1.get_size() - 1);

    for (int ind = static_cast<int>(v1.get_size()) - 1; 0 <= ind; ind--) {
        *it1-- = v2[v2.get_size() - ind - 1];
    }

    for (size_t ind = 0; ind < v2.get_size(); ind++) {
        assert(v1[ind] == v2[v2.get_size() - ind - 1]);
    }
}

/**
 * @brief Self-test implementations
 */
static void test_iterator_point() {
    struct Point {
        double x = 0.0, y = 0.0, z = 0.0;

        Point() = default;
        Point(double x, double y, double z) : x(x), y(y), z(z) {}
    };

    // NOLINTNEXTLINE(*-avoid-c-arrays)
    Point a1[] = {Point(1, 2, 3), Point(10, 20, 30), Point(-1, -1, -1)};

    data_structures::detail::Iterator<Point> it1(a1);

    assert(it1->x == 1.0 && it1->y == 2.0 && it1->z == 3.0);

    it1->x = 5.5;
    assert(a1[0].x == 5.5);

    ++it1;
    assert(it1->x == 10.0 && it1->y == 20.0 && it1->z == 30.0);

    --it1;
    assert(it1->x == 5.5);
}

/**
 * @brief Self-test implementations
 */
static void tests() {
    test_vector_int();
    test_vector_string();
    test_vector_point();

    test_iterator_int();
    test_iterator_string();
    test_iterator_point();

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    tests();  // run self test implementation.
    return 0;
}

/// @endcond
