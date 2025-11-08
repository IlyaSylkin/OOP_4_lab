#pragma once
#include "Figure.h"
#include <vector>
#include <cmath>
#include <stdexcept>

template <Scalar T>
class Rhombus : public Figure<T>
{
    std::unique_ptr<Point<T>> vertices[4];

public:
    Rhombus()
    {
        for (int i = 0; i < 4; ++i)
            vertices[i] = std::make_unique<Point<T>>();
    }

    Rhombus(const std::vector<Point<T>> &points)
    {
        if (points.size() != 4)
            throw std::invalid_argument("Rhombus requires exactly 4 points");
        for (int i = 0; i < 4; ++i)
            vertices[i] = std::make_unique<Point<T>>(points[i]);
    }

    // Конструктор для ромба по центру, полудиагоналям и углу
    Rhombus(const Point<T>& center, T horizontal_diag, T vertical_diag)
    {
        vertices[0] = std::make_unique<Point<T>>(center.x, center.y + vertical_diag/2);
        vertices[1] = std::make_unique<Point<T>>(center.x + horizontal_diag/2, center.y);
        vertices[2] = std::make_unique<Point<T>>(center.x, center.y - vertical_diag/2);
        vertices[3] = std::make_unique<Point<T>>(center.x - horizontal_diag/2, center.y);
    }

    Rhombus(const Rhombus &other) : Rhombus()
    {
        for (int i = 0; i < 4; ++i)
        {
            *vertices[i] = *other.vertices[i];
        }
    }

    Rhombus &operator=(const Rhombus &other)
    {
        if (this != &other)
        {
            for (int i = 0; i < 4; ++i)
            {
                *vertices[i] = *other.vertices[i];
            }
        }
        return *this;
    }

    Rhombus(Rhombus &&other) noexcept
    {
        for (int i = 0; i < 4; ++i)
        {
            vertices[i] = std::move(other.vertices[i]);
        }
    }

    Rhombus &operator=(Rhombus &&other) noexcept
    {
        if (this != &other)
        {
            for (int i = 0; i < 4; ++i)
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
        return Point<T>(x / 4, y / 4);
    }

    double area() const override
    {
        // Формула Гаусса для единообразия
        double area = 0;
        for (int i = 0; i < 4; ++i)
        {
            int j = (i + 1) % 4;
            if (vertices[i] && vertices[j])
            {
                area += vertices[i]->x * vertices[j]->y - vertices[j]->x * vertices[i]->y;
            }
        }
        return std::abs(area) / 2.0;
    }

    void print_vertices() const override
    {
        for (int i = 0; i < 4; ++i)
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
        os << "Rhombus vertices: ";
        for (int i = 0; i < 4; ++i)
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
        std::cout << "Enter 4 points for Rhombus (x y for each point):" << std::endl;
        std::cout << "Enter vertices in order (top, right, bottom, left):" << std::endl;
        for (int i = 0; i < 4; ++i)
        {
            std::cout << "Vertex " << (i + 1) << ": ";
            if (!vertices[i])
            {
                vertices[i] = std::make_unique<Point<T>>();
            }
            is >> *vertices[i];
        }
    }

    friend std::ostream &operator<<(std::ostream &os, const Rhombus<T> &rhomb)
    {
        rhomb.print(os);
        return os;
    }

    friend std::istream &operator>>(std::istream &is, Rhombus<T> &rhomb)
    {
        rhomb.read(is);
        return is;
    }
};