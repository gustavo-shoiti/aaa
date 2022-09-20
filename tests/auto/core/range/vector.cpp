#include "gtest/gtest.h"

#include "deep/core/vector.hpp"

#include <vector>
#include <thread>

#include <iostream>

namespace {

template <typename T>
void show_all(const deep::core::vector<T> &v)
{
    std::cout << "values: ";
    for (decltype(v.get_size()) x = 0; x < v.get_size(); ++x)
        std::cout << v[x] << " ";

    std::cout << std::endl;

    std::cout << "size..: " << v.get_size() << std::endl;
}

}

TEST(ContainerVector, TrivialVector)
{
    deep::core::vector<int> my_vector(512, 5);

    my_vector.insert(0, deep::core::vector<int>({1,2,3,4,5,6,7,8,9,0}));

    my_vector.clear();
    my_vector.emplace_back(1);

    deep::core::vector<int> other;
    other.emplace_back(2);
    other.emplace_back(3);

    ASSERT_EQ(my_vector.get_size(), 1);
    ASSERT_EQ(other.get_size(), 2);

    other.swap(my_vector);

    ASSERT_EQ(other.get_size(), 1);
    ASSERT_EQ(my_vector.get_size(), 2);

    ASSERT_TRUE(my_vector == deep::core::vector<int>({2, 3}));
    ASSERT_TRUE(other == deep::core::vector<int>({1}));

    other.clear();
    ASSERT_EQ(other.get_size(), 0);

    for (int x = 1; x < 11; ++x)
        other.insert_back(x);

    ASSERT_TRUE(other == deep::core::vector<int>({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}));

    other.resize(5);
    ASSERT_TRUE(other == deep::core::vector<int>({1, 2, 3, 4, 5}));

    ASSERT_EQ(other.get_size(), 5);

    other.resize(10, 4);
    ASSERT_TRUE(other == deep::core::vector<int>({1, 2, 3, 4, 5, 4, 4, 4, 4, 4}));

    other.shrink_to_fit();

    ASSERT_EQ(other.get_capacity(), other.get_size());
    ASSERT_TRUE(other != my_vector);

    other = my_vector;

    ASSERT_TRUE(other == deep::core::vector<int>({2, 3}));
    ASSERT_TRUE(other == my_vector);

    other.resize(4, 5);
    other.remove(0, 2);

    ASSERT_TRUE(other == deep::core::vector<int>({5, 5}));

    deep::core::vector<int> vector_to_insert;
    vector_to_insert.append(15);
    vector_to_insert.append(30);
    vector_to_insert.append(15);

    other.insert(1, vector_to_insert);

    ASSERT_TRUE(other == deep::core::vector<int>({5, 15, 30, 15, 5}));
}

TEST(ContainerVector, ConstTrivialVector)
{
    deep::core::vector<const int> my_vector;
    my_vector.emplace_back(1);

    deep::core::vector<const int> other;
    other.emplace_back(2);
    other.emplace_back(3);

    ASSERT_EQ(my_vector.get_size(), 1);
    ASSERT_EQ(other.get_size(), 2);

    other.swap(my_vector);

    ASSERT_EQ(other.get_size(), 1);
    ASSERT_EQ(my_vector.get_size(), 2);

    ASSERT_TRUE(my_vector == deep::core::vector<int>({2, 3}));
    ASSERT_TRUE(other == deep::core::vector<int>({1}));

    ASSERT_TRUE(other.reserve(1024));
    ASSERT_EQ(other.get_capacity(), 1024);

    ASSERT_TRUE(other.reserve(2));
    ASSERT_EQ(other.get_capacity(), 1024);

    other.clear();
    ASSERT_EQ(other.get_capacity(), 1024);
    ASSERT_EQ(other.get_size(), 0);

    for (int x = 1; x < 11; ++x)
        other.insert_back(x);

    ASSERT_TRUE(other == deep::core::vector<int>({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}));

    other.resize(5);
    ASSERT_TRUE(other == deep::core::vector<int>({1, 2, 3, 4, 5}));

    ASSERT_EQ(other.get_capacity(), 1024);
    ASSERT_EQ(other.get_size(), 5);

    other.resize(10, 4);
    ASSERT_TRUE(other == deep::core::vector<int>({1, 2, 3, 4, 5, 4, 4, 4, 4, 4}));

    other.shrink_to_fit();

    ASSERT_EQ(other.get_capacity(), other.get_size());
    ASSERT_TRUE(other != my_vector);

    other = my_vector;

    ASSERT_TRUE(other == deep::core::vector<int>({2, 3}));
    ASSERT_TRUE(other == my_vector);

    other.resize(4, 5);
    other.remove(0, 2);

    ASSERT_TRUE(other == deep::core::vector<int>({5, 5}));

    deep::core::vector<const int> vector_to_insert;
    vector_to_insert.append(15);
    vector_to_insert.append(30);
    vector_to_insert.append(15);

    other.insert(1, vector_to_insert);

    ASSERT_TRUE(other == deep::core::vector<int>({5, 15, 30, 15, 5}));
}

TEST(ContainerVector, StandardLayoutVector)
{
    struct my_struct {
        my_struct() {}
        my_struct(int d, int e, int f) : a(d), b(e), c(f) {}
        my_struct(const my_struct &o) noexcept : a(o.a), b(o.b), c(o.c) {}
        ~my_struct() {}

        int a;
        int b;
        int c;

        bool operator==(const my_struct &o) const { return a == o.a && b == o.b && c == o.c; }
    };

    deep::core::vector<my_struct> my_vector;
    my_vector.emplace_back(0, 0, 0);

    deep::core::vector<my_struct> your_vector;
    your_vector.emplace_back(1, 1, 1);
    your_vector.emplace_back(1, 1, 2);

    ASSERT_EQ(my_vector.get_size(), 1);
    ASSERT_EQ(your_vector.get_size(), 2);

    your_vector.swap(my_vector);

    ASSERT_EQ(your_vector.get_size(), 1);
    ASSERT_EQ(my_vector.get_size(), 2);

    ASSERT_TRUE(your_vector == deep::core::vector<my_struct>({my_struct(0, 0, 0)}));

    my_vector = your_vector;
    your_vector.clear();
    your_vector = my_vector;

    ASSERT_TRUE(your_vector == my_vector);

    your_vector.clear();
    your_vector.insert_front(my_struct(1, 2, 3));
    your_vector.emplace(0, 4, 5, 6);
    your_vector.emplace(0, 7, 8, 9);

    ASSERT_TRUE(your_vector == deep::core::vector<my_struct>({my_struct(7,8,9),
                                                              my_struct(4,5,6),
                                                              my_struct(1,2,3)}));

    ASSERT_TRUE(your_vector[0] == my_struct(7,8,9));
    ASSERT_TRUE(your_vector[1] == my_struct(4,5,6));
    ASSERT_TRUE(your_vector[2] == my_struct(1,2,3));

    my_vector.clear();
    my_vector.emplace_back(1, 2, 3);
    my_vector.emplace_back(4, 5, 6);
    my_vector.emplace_back(7, 8, 9);
    my_vector.shrink_to_fit();

    ASSERT_TRUE(my_vector == deep::core::vector<my_struct>({my_struct(1,2,3),
                                                            my_struct(4,5,6),
                                                            my_struct(7,8,9)}));

    ASSERT_TRUE(my_vector[0] == my_struct(1,2,3));
    ASSERT_TRUE(my_vector[1] == my_struct(4,5,6));
    ASSERT_TRUE(my_vector[2] == my_struct(7,8,9));

    deep::core::vector<my_struct> our_vector(std::move(your_vector));
    ASSERT_TRUE(your_vector.is_empty());

    your_vector = std::move(our_vector);
    ASSERT_TRUE(our_vector.is_empty());

    our_vector = your_vector;
}

TEST(ContainerVector, NonStandardLayoutVector)
{
    struct my_struct {
        my_struct() {}
        my_struct(int d, int e, int f) noexcept : a(d), b(e), c(f) {}
        my_struct(const my_struct &o) : a(o.a), b(o.b), c(o.c) {}
        ~my_struct() {}

        int a;
        int b;

        bool operator==(const my_struct &o) const { return a == o.a && b == o.b && c == o.c; }

    private:
        int c;
    };

    deep::core::vector<my_struct> my_vector;
    my_vector.emplace_back(0, 0, 0);

    deep::core::vector<my_struct> your_vector;
    your_vector.emplace_back(1, 1, 1);
    your_vector.emplace_back(1, 1, 2);

    ASSERT_EQ(my_vector.get_size(), 1);
    ASSERT_EQ(your_vector.get_size(), 2);

    your_vector.swap(my_vector);

    ASSERT_EQ(your_vector.get_size(), 1);
    ASSERT_EQ(my_vector.get_size(), 2);

    ASSERT_TRUE(your_vector == deep::core::vector<my_struct>({my_struct(0, 0, 0)}));

    my_vector = your_vector;
    your_vector.clear();
    your_vector = my_vector;

    ASSERT_TRUE(your_vector == my_vector);

    your_vector.clear();
    your_vector.emplace(0, 1, 2, 3);
    your_vector.emplace(0, 4, 5, 6);
    your_vector.emplace(0, 7, 8, 9);

    ASSERT_TRUE(your_vector == deep::core::vector<my_struct>({my_struct(7,8,9),
                                                              my_struct(4,5,6),
                                                              my_struct(1,2,3)}));

    ASSERT_TRUE(your_vector[0] == my_struct(7,8,9));
    ASSERT_TRUE(your_vector[1] == my_struct(4,5,6));
    ASSERT_TRUE(your_vector[2] == my_struct(1,2,3));

    my_vector.clear();
    my_vector.emplace_back(1, 2, 3);
    my_vector.emplace_back(4, 5, 6);
    my_vector.emplace_back(7, 8, 9);
    my_vector.shrink_to_fit();

    ASSERT_TRUE(my_vector == deep::core::vector<my_struct>({my_struct(1,2,3),
                                                            my_struct(4,5,6),
                                                            my_struct(7,8,9)}));

    ASSERT_TRUE(my_vector[0] == my_struct(1,2,3));
    ASSERT_TRUE(my_vector[1] == my_struct(4,5,6));
    ASSERT_TRUE(my_vector[2] == my_struct(7,8,9));

    deep::core::vector<my_struct> our_vector(std::move(your_vector));
    ASSERT_TRUE(your_vector.is_empty());

    your_vector = std::move(our_vector);
    ASSERT_TRUE(our_vector.is_empty());

    our_vector = your_vector;
}

TEST(ContainerVector, PointerVector)
{
    struct struct_base {
        int b;
    };

    struct struct_derived : struct_base {
        int a;
    };

    int a = 0, b = 0, c = 0;

    deep::core::vector<int *> vector_01;

    vector_01.append(&a);
    vector_01.append(&b);
    vector_01.append(&c);
    vector_01.append(&a);

    *vector_01[0] = 1;
    *vector_01[1] = 2;
    *vector_01[2] = 3;
    *vector_01[3] = 4;

    ASSERT_EQ(vector_01[0], &a);
    ASSERT_EQ(vector_01[1], &b);
    ASSERT_EQ(vector_01.at(2), &c);
    ASSERT_EQ(vector_01.at(3), &a);

    ASSERT_EQ(*vector_01[0], 4);
    ASSERT_EQ(*vector_01[1], 2);
    ASSERT_EQ(*vector_01.at(2), 3);
    ASSERT_EQ(*vector_01.at(3), 4);

    ASSERT_EQ(vector_01[0], vector_01[3]);

    deep::core::vector<int *> vector_02(vector_01);

    vector_02.remove(vector_02.get_size() - 1);

    ASSERT_TRUE(*vector_02[2] == 3);
}

TEST(ContainerVector, ReferenceType)
{
    deep::core::vector<std::thread> threads;
    bool executed = false;

    threads.emplace_back([&executed]() {
        executed = true;
    });

    for (decltype(auto) th : threads)
        th.join();

    ASSERT_TRUE(executed);
}

TEST(ContainerVector, CopyEmptyVector)
{
    deep::core::vector<int> empty_vector;
    deep::core::vector<int> another_empty_vector(empty_vector);

    struct non_pod_type {
        non_pod_type(int &n) : n_(n) {
            this->n_++;
        }

        non_pod_type(const non_pod_type &other) : n_(other.n_) {
            this->n_++;
        }

        ~non_pod_type() {
            this->n_ = 0;
        }

        int &n_;
    };

    ASSERT_FALSE(std::is_pod<non_pod_type>::value);

    deep::core::vector<non_pod_type> empty_vector_npt;
    deep::core::vector<non_pod_type> another_empty_vector_npt(empty_vector_npt);
}

TEST(ContainerVector, RemoveAllElements)
{
    deep::core::vector<std::string> vector{"1", "2", "3", "4", "5", "6", "7", "8"};

    while (true) {
        vector.remove(vector.get_size() - 1);
        if (vector.is_empty())
            break;
    }

    ASSERT_TRUE(vector.is_empty());
}

TEST(ContainerVector, RemoveMiddle)
{
    deep::core::vector<std::string> vector{"1", "2", "3", "4", "5", "6", "7", "8"};

    auto old_size = vector.get_size();
    unsigned int pos = 1;
    unsigned int count = 5;

    vector.remove(pos, count);

    ASSERT_EQ(vector.get_size(), old_size - count);
}
