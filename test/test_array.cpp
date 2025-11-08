#include <gtest/gtest.h>
#include "../include/Array.h"

TEST(ArrayTests, CreateEmptyArray) 
{
    Array<int> arr;
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0);
}

TEST(ArrayTests, AddElementsToArray) 
{
    Array<double> arr;
    arr.push_back(1.5);
    arr.push_back(2.7);
    arr.push_back(3.9);

    EXPECT_EQ(arr.size(), 3);
    EXPECT_DOUBLE_EQ(arr[0], 1.5);
    EXPECT_DOUBLE_EQ(arr[1], 2.7);
    EXPECT_DOUBLE_EQ(arr[2], 3.9);
}

TEST(ArrayTests, MoveElementsWhenAdding) 
{
    Array<std::string> arr;
    std::string text = "hello";
    arr.push_back(std::move(text));

    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0], "hello");
    EXPECT_TRUE(text.empty());
}

TEST(ArrayTests, RemoveElementFromMiddle) 
{
    Array<char> arr;
    arr.push_back('a');
    arr.push_back('b');
    arr.push_back('c');
    
    arr.erase(1);
    
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 'a');
    EXPECT_EQ(arr[1], 'c');
}

TEST(ArrayTests, CopyArrayContent) 
{
    Array<float> first;
    first.push_back(1.1f);
    first.push_back(2.2f);

    Array<float> second(first);
    
    EXPECT_EQ(second.size(), first.size());
    EXPECT_FLOAT_EQ(second[0], first[0]);
    EXPECT_FLOAT_EQ(second[1], first[1]);
}

TEST(ArrayTests, MoveArrayContent) 
{
    Array<int> source;
    source.push_back(10);
    source.push_back(20);

    Array<int> destination(std::move(source));
    
    EXPECT_EQ(destination.size(), 2);
    EXPECT_EQ(destination[0], 10);
    EXPECT_EQ(destination[1], 20);
    EXPECT_EQ(source.size(), 0);
}

TEST(ArrayTests, AssignArrayToAnother) 
{
    Array<long> first;
    first.push_back(100L);
    first.push_back(200L);

    Array<long> second;
    second = first;

    EXPECT_EQ(second.size(), 2);
    EXPECT_EQ(second[0], 100L);
    EXPECT_EQ(second[1], 200L);
}

TEST(ArrayTests, MoveAssignArray) 
{
    Array<int> source;
    source.push_back(5);
    source.push_back(15);

    Array<int> target;
    target = std::move(source);

    EXPECT_EQ(target.size(), 2);
    EXPECT_EQ(target[0], 5);
    EXPECT_EQ(target[1], 15);
    EXPECT_EQ(source.size(), 0);
}

TEST(ArrayTests, AccessInvalidIndexThrows) 
{
    Array<int> arr;
    arr.push_back(42);

    EXPECT_THROW(arr[5], std::out_of_range);
    EXPECT_THROW(arr[1000], std::out_of_range);
}

TEST(ArrayTests, RemoveInvalidIndexThrows) 
{
    Array<int> arr;
    arr.push_back(42);

    EXPECT_THROW(arr.erase(5), std::out_of_range);
    EXPECT_THROW(arr.erase(1), std::out_of_range);
}

TEST(ArrayTests, HandleManyElements) 
{
    Array<size_t> arr;

    for (size_t i = 0; i < 50; ++i) {
        arr.push_back(i * 2);
    }

    EXPECT_EQ(arr.size(), 50);
    for (size_t i = 0; i < 50; ++i) {
        EXPECT_EQ(arr[i], i * 2);
    }
}

TEST(ArrayTests, ResetArray) 
{
    Array<bool> arr;
    arr.push_back(true);
    arr.push_back(false);
    
    EXPECT_FALSE(arr.empty());
    
    arr.clear();
    
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0);
}