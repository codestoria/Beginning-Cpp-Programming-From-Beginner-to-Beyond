// Section 20
// std::array - Fixed‑size container from the C++ Standard Library

#include <iostream>
#include <array>
#include <algorithm>
#include <numeric>  // Provides numeric algorithms such as std::accumulate

// Print contents of an std::array.
// The size N is deduced automatically from the argument, so one function template works for arrays of any length.
template <std::size_t N>
void display(const std::array<int, N> &arr) {
    std::cout << "[ ";

    for (const auto &i : arr) {
        std::cout << i << " ";
    }

    std::cout << "]" << std::endl;
}

void test1() {
    std::cout << "\nTest1 =========================" << std::endl;
    std::array<int, 5> arr1{1, 2, 3, 4, 5};
    std::array<int, 5> arr2;

    display(arr1);
    display(arr2);  // Default-initialized with indeterminate values; reading them is UB in C++

    arr2 = {10, 20, 30, 40, 50};

    display(arr1);
    display(arr2);

    std::cout << "Size of arr1 is: " << arr1.size() << std::endl;  // 5
    std::cout << "Size of arr2 is: " << arr2.size() << std::endl;  // 5

    arr1[0] = 1000;
    arr1.at(1) = 2000;

    display(arr1);

    std::cout << "Front of arr2: " << arr2.front() << std::endl;  // 10
    std::cout << "Back of arr2: " << arr2.back() << std::endl;    // 50
}

void test2() {
    std::cout << "\nTest2 =========================" << std::endl;
    std::array<int, 5> arr1{1, 2, 3, 4, 5};
    std::array<int, 5> arr2{10, 20, 30, 40, 50};

    display(arr1);
    display(arr2);

    arr1.fill(0);

    display(arr1);
    display(arr2);

    arr1.swap(arr2);

    display(arr1);
    display(arr2);
}

void test3() {
    std::cout << "\nTest3 =========================" << std::endl;
    std::array<int, 5> arr1{1, 2, 3, 4, 5};

    int *ptr = arr1.data();  // Obtain pointer to the underlying raw array storage
    std::cout << ptr << std::endl;
    *ptr = 10000;  // Modify first element through raw pointer

    display(arr1);
}

void test4() {
    std::cout << "\nTest4 =========================" << std::endl;
    std::array<int, 5> arr1{2, 1, 4, 5, 3};
    display(arr1);

    std::sort(arr1.begin(), arr1.end());  // Sort array elements in ascending order
    display(arr1);

    std::sort(arr1.rbegin(), arr1.rend());  // Sort array elements in descending order
    display(arr1);
}

void test5() {
    std::cout << "\nTest5 =========================" << std::endl;
    std::array<int, 5> arr1{2, 1, 4, 5, 3};

    std::array<int, 5>::iterator min_num = std::min_element(arr1.begin(), arr1.end());
    auto max_num = std::max_element(arr1.begin(), arr1.end());

    std::cout << "min: " << *min_num << " , max: " << *max_num << std::endl;
}

void test6() {
    std::cout << "\nTest6 =========================" << std::endl;
    std::array<int, 5> arr1{2, 1, 3, 3, 5};

    auto adjacent = std::adjacent_find(arr1.begin(), arr1.end());  // Find first pair of equal adjacent elements
    if (adjacent != arr1.end()) {
        std::cout << "Adjacent element found with value: " << *adjacent << std::endl;
    } else {
        std::cout << "No adjacent elements found" << std::endl;
    }
}

void test7() {
    std::cout << "\nTest7 =========================" << std::endl;
    std::array<int, 5> arr1{1, 2, 3, 4, 5};

    // std::accumulate is defined in <numeric> header
    int sum = std::accumulate(arr1.begin(), arr1.end(), 0);  // Sum all elements, initial value = 0
    std::cout << "Sum of the elements in arr1 is: " << sum << std::endl;
}

void test8() {
    std::cout << "\nTest8 =========================" << std::endl;
    std::array<int, 10> arr1{1, 2, 3, 1, 2, 3, 3, 3, 3, 3};

    int count = std::count(arr1.begin(), arr1.end(), 3);  // Count occurrences of value 3
    std::cout << "Found 3 : " << count << " times" << std::endl;
}

void test9() {
    std::cout << "\nTest9 =========================" << std::endl;
    std::array<int, 10> arr1{1, 2, 3, 50, 60, 70, 80, 200, 300, 400};

    // Count elements whose value satisfies: greater than 10 and less than 200
    int count = std::count_if(arr1.begin(), arr1.end(),
        [](int x) { return x > 10 && x < 200; });
    std::cout << "Found : " << count << " matches" << std::endl;
}

int main() {
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    test7();
    test8();
    test9();

    return 0;
}
