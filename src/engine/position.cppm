module;

#include <glm/glm.hpp>

export module engine:position;

export template<typename T>
struct Position : glm::vec<3, T, glm::packed_highp> {
    Position() = default;

    Position(T x, T y, T z);

    bool operator==(Position<T> other) const;

    bool operator!=(Position<T> other) const;

    bool operator<(Position<T> other) const;

    Position<T> operator+(Position<T> other) const;

    void operator+=(Position<T> other);
};
