module engine;

template<typename T>
Position<T>::Position(T x, T y, T z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

template<typename T>
bool Position<T>::operator==(Position<T> other) const {
    return this->x == other.x && this->y == other.y && this->z == other.z;
}

template<typename T>
bool Position<T>::operator!=(Position<T> other) const {
    return !(*this == other);
}

template<typename T>
bool Position<T>::operator<(Position<T> other) const {
    return this->x < other.x || (this->x == other.x && this->y < other.y) ||
           (this->x == other.x && this->y == other.y && this->z < other.z);
}

template<typename T>
Position<T> Position<T>::operator+(Position<T> other) const {
    return Position<T>(
        this->x + other.x,
        this->y + other.y,
        this->z + other.z
    );
}

template<typename T>
void Position<T>::operator+=(Position<T> other) {
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
}

template struct Position<int>;
template struct Position<float>;
