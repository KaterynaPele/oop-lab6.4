#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <string>

template <typename T>
class ParamArray {
private:
    size_t size_;
    T* data_;

public:
    ParamArray() : size_(0), data_(nullptr) {}

    explicit ParamArray(size_t n) : size_(n), data_(n ? new T[n] : nullptr) {}

    ParamArray(const ParamArray& other)
        : size_(other.size_), data_(other.size_ ? new T[other.size_] : nullptr) {
        for (size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
    }

    ParamArray(ParamArray&& other) noexcept : size_(other.size_), data_(other.data_) {
        other.size_ = 0;
        other.data_ = nullptr;
    }

    ~ParamArray() { delete[] data_; }

    ParamArray& operator=(const ParamArray& other) {
        if (this == &other) return *this;

        T* newData = other.size_ ? new T[other.size_] : nullptr;
        for (size_t i = 0; i < other.size_; ++i) newData[i] = other.data_[i];

        delete[] data_;
        data_ = newData;
        size_ = other.size_;
        return *this;
    }

    ParamArray& operator=(ParamArray&& other) noexcept {
        if (this == &other) return *this;

        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    T& operator[](size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }

    bool operator==(const ParamArray& other) const {
        if (size_ != other.size_) return false;
        for (size_t i = 0; i < size_; ++i) {
            if (!(data_[i] == other.data_[i])) return false;
        }
        return true;
    }

    bool operator!=(const ParamArray& other) const { return !(*this == other); }

    bool operator<(const ParamArray& other) const {
        return std::lexicographical_compare(data_, data_ + size_, other.data_, other.data_ + other.size_);
    }

    bool operator>(const ParamArray& other) const { return other < *this; }
    bool operator<=(const ParamArray& other) const { return !(*this > other); }
    bool operator>=(const ParamArray& other) const { return !(*this < other); }

    size_t size() const { return size_; }

    void input(const std::string& name) {
        for (size_t i = 0; i < size_; ++i) {
            std::cout << name << "[" << i << "] = ";
            std::cin >> data_[i];
        }
    }

    void print(const std::string& name) const {
        std::cout << name << " = [ ";
        for (size_t i = 0; i < size_; ++i) std::cout << data_[i] << " ";
        std::cout << "]\n";
    }
};

template <typename T>
void demo(const std::string& typeName) {
    std::cout << "\n=== ParamArray<" << typeName << "> ===\n";

    size_t n, m;
    std::cout << "Enter size of array A: ";
    std::cin >> n;
    ParamArray<T> A(n);
    A.input("A");

    std::cout << "Enter size of array B: ";
    std::cin >> m;
    ParamArray<T> B(m);
    B.input("B");

    A.print("A");
    B.print("B");

    if (A.size() > 0) {
        size_t idx;
        T value;
        std::cout << "Enter index of A to modify: ";
        std::cin >> idx;

        if (idx < A.size()) {
            std::cout << "Enter new value: ";
            std::cin >> value;
            A[idx] = value;
            A.print("A after modification");
        }
        else {
            std::cout << "Index is out of range for array A.\n";
        }
    }

    ParamArray<T> C;
    C = A;
    C.print("C (after C = A)");

    std::cout << std::boolalpha;
    std::cout << "A == B: " << (A == B) << "\n";
    std::cout << "A != B: " << (A != B) << "\n";
    std::cout << "A <  B: " << (A < B) << "\n";
    std::cout << "A >  B: " << (A > B) << "\n";
    std::cout << "A <= B: " << (A <= B) << "\n";
    std::cout << "A >= B: " << (A >= B) << "\n";
}

int main() {
    std::cout << "Lab work: template class of parameterized array\n";

    // Template instantiation demonstration
    demo<int>("int");
    demo<double>("double");

    return 0;
}