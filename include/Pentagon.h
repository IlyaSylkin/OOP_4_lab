#pragma once
#include "Figure.h"
#include <vector>
#include <cmath>
#include <stdexcept>

template <Scalar T>
class Pentagon : public Figure<T>
{
    std::unique_ptr<Point<T>> vertices[5];

public:
    Pentagon()
    {
        for (int i = 0; i < 5; ++i)
            vertices[i] = std::make_unique<Point<T>>();
    }

    Pentagon(const std::vector<Point<T>> &points)
    {
        if (points.size() != 5)
            throw std::invalid_argument("Pentagon requires exactly 5 points");
        for (int i = 0; i < 5; ++i)
            vertices[i] = std::make_unique<Point<T>>(points[i]);
    }

    // Конструктор для правильного пятиугольника (вписан в окружность)
    Pentagon(const Point<T>& center, T radius)
    {
        for (int i = 0; i < 5; ++i)
        {
            double angle = 2 * M_PI * i / 5;
            T x = center.x + radius * std::cos(angle);
            T y = center.y + radius * std::sin(angle);
            vertices[i] = std::make_unique<Point<T>>(x, y);
        }
    }

    Pentagon(const Pentagon &other) : Pentagon()
    {
        for (int i = 0; i < 5; ++i)
        {
            *vertices[i] = *other.vertices[i];
        }
    }

    Pentagon &operator=(const Pentagon &other)
    {
        if (this != &other)
        {
            for (int i = 0; i < 5; ++i)
            {
                *vertices[i] = *other.vertices[i];
            }
        }
        return *this;
    }

    Pentagon(Pentagon &&other) noexcept
    {
        for (int i = 0; i < 5; ++i)
        {
            vertices[i] = std::move(other.vertices[i]);
        }
    }

    Pentagon &operator=(Pentagon &&other) noexcept
    {
        if (this != &other)
        {
            for (int i = 0; i < 5; ++i)
            {
                vertices[i] = std::move(other.vertices[i]);
            }
        }
        return *this;
    }

    Point<T> geocenter() const override
    {
        T x = 0, y = 0;
        for (const auto &v : vertices)
        {
            if (v)
            {
                x += v->x;
                y += v->y;
            }
        }
        return Point<T>(x / 5, y / 5);
    }

    double area() const override
    {
        double area = 0;
        for (int i = 0; i < 5; ++i)
        {
            int j = (i + 1) % 5;
            if (vertices[i] && vertices[j])
            {
                area += vertices[i]->x * vertices[j]->y - vertices[j]->x * vertices[i]->y;
            }
        }
        return std::abs(area) / 2.0;
    }

    void print_vertices() const override
    {
        for (int i = 0; i < 5; ++i)
        {
            if (vertices[i])
            {
                std::cout << *vertices[i] << " ";
            }
        }
        std::cout << std::endl;
    }

    void print(std::ostream &os) const override
    {
        os << "Pentagon vertices: ";
        for (int i = 0; i < 5; ++i)
        {
            if (vertices[i])
            {
                os << *vertices[i] << " ";
            }
        }
        os << "| Geocenter: " << geocenter() << " | Area: " << area();
    }

    void read(std::istream &is) override
    {
        std::cout << "Enter 5 points for Pentagon (x y for each point):" << std::endl;
        for (int i = 0; i < 5; ++i)
        {
            std::cout << "Point " << (i + 1) << ": ";
            if (!vertices[i])
            {
                vertices[i] = std::make_unique<Point<T>>();
            }
            is >> *vertices[i];
        }
    }

    friend std::ostream &operator<<(std::ostream &os, const Pentagon<T> &pent)
    {
        pent.print(os);
        return os;
    }

    friend std::istream &operator>>(std::istream &is, Pentagon<T> &pent)
    {
        pent.read(is);
        return is;
    }
};