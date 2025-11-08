#include <gtest/gtest.h>
#include "../include/Point.h"

TEST(PointTests, CreateDefaultPoint)
{
    Point<int> p;
    EXPECT_EQ(p.x, 0);
    EXPECT_EQ(p.y, 0);
}

TEST(PointTests, CreatePointWithValues)
{
    Point<float> p(1.5f, 2.7f);
    EXPECT_FLOAT_EQ(p.x, 1.5f);
    EXPECT_FLOAT_EQ(p.y, 2.7f);
}

TEST(PointTests, DisplayPointFormat)
{
    Point<long> p(100, 200);
    std::ostringstream output;
    output << p;
    EXPECT_EQ(output.str(), "(100, 200)");
}

TEST(PointTests, ReadPointFromInput)
{
    Point<int> p;
    std::istringstream input("42 84");
    input >> p;
    EXPECT_EQ(p.x, 42);
    EXPECT_EQ(p.y, 84);
}

TEST(PointTests, AddTwoPoints)
{
    Point<double> a(1.1, 2.2);
    Point<double> b(0.9, 1.8);
    
    Point<double> result = a + b;
    EXPECT_DOUBLE_EQ(result.x, 2.0);
    EXPECT_DOUBLE_EQ(result.y, 4.0);
}

TEST(PointTests, DividePointByNumber)
{
    Point<double> p(8.0, 12.0);
    
    Point<double> result = p / 4.0;
    EXPECT_DOUBLE_EQ(result.x, 2.0);
    EXPECT_DOUBLE_EQ(result.y, 3.0);
}

TEST(PointTests, VerifyScalarTypes)
{
    // Просто проверяем, что компилируется с разными скалярными типами
    Point<int> int_point;
    Point<double> double_point;
    Point<float> float_point;
    
    EXPECT_TRUE(true); // Если компилируется - уже хорошо
}