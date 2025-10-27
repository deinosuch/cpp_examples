#ifndef _array_h_
#define _array_h_

#include <vector>
#include <iostream>
#include <cstdlib>
#include <exception>
#include <iterator>
#include <type_traits>

namespace lib
{

    constexpr size_t DEFAULT_BLOCK_SIZE = 10;
    constexpr char PRINT_START = '[';
    constexpr char PRINT_END = ']';

    const char PRINT_SEPERATOR[] = ", ";

    template <typename element>
    class Array
    {
    private:
        std::vector<element *> data_;
        size_t block_size_;
        size_t count_;
        size_t capacity_;

        void add_block_();
        void remove_block_();

        element &access(size_t index);
        const element &access(size_t index) const;

        void pop_items(size_t amount);
        void pop_all();
        void push_array(const Array<element> &other);

    public:
        Array(size_t block_size = DEFAULT_BLOCK_SIZE);
        Array(std::initializer_list<element> items);
        Array(const Array<element> &other);
        Array(Array<element> &&other) noexcept;
        ~Array() noexcept;

        Array<element> &operator=(const Array<element> &other);
        Array<element> &operator=(Array<element> &&other) noexcept;

        size_t size() const;
        size_t capacity() const;

        void print(std::ostream &stream = std::cout) const;

        void push_back(const element &item);
        void push_back(element &&item);
        void pop_back();

        element &at(size_t index);
        const element &at(size_t index) const;
        element &operator[](size_t index);
        const element &operator[](size_t index) const;

        template <bool constant>
        class iterator_base;

        using iterator = iterator_base<false>;
        using const_iterator = iterator_base<true>;

        iterator begin()
        {
            return iterator(this, 0);
        }
        iterator end()
        {
            return iterator(this, count_);
        }
        const_iterator begin() const
        {
            return const_iterator(this, 0);
        }
        const_iterator end() const
        {
            return const_iterator(this, count_);
        }
        const_iterator cbegin() const
        {
            return const_iterator(this, 0);
        }
        const_iterator cend() const
        {
            return const_iterator(this, count_);
        }
    };

    template <typename element>
    Array<element>::Array(size_t block_size) : block_size_(block_size), count_(0), capacity_(0) {}

    template <typename element>
    Array<element>::Array(std::initializer_list<element> items) : block_size_(DEFAULT_BLOCK_SIZE), count_(0), capacity_(0)
    {
        for (auto &item : items)
        {
            try
            {
                this->push_back(item);
            }
            catch (...)
            {
                pop_all();
                throw;
            }
        }
    }

    template <typename element>
    Array<element>::Array(const Array<element> &other) : block_size_(other.block_size_), count_(0), capacity_(0)
    {
        try
        {
            push_array(other);
        }
        catch (...)
        {
            pop_all();
            throw;
        }
    }

    template <typename element>
    Array<element>::Array(Array<element> &&other) noexcept
    {
        std::swap(data_, other.data_);
        std::swap(block_size_, other.block_size_);
        std::swap(count_, other.count_);
        std::swap(capacity_, other.capacity_);

        other.pop_all();
    }

    template <typename element>
    Array<element>::~Array() noexcept
    {
        pop_all();
    }

    template <typename element>
    Array<element> &Array<element>::operator=(const Array<element> &other)
    {
        pop_all();
        block_size_ = other.block_size_;
        try
        {
            push_array(other);
        }
        catch (...)
        {
            pop_all();
            throw;
        }

        return *this;
    }

    template <typename element>
    Array<element> &Array<element>::operator=(Array<element> &&other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        pop_all();
        std::swap(block_size_, other.block_size_);
        std::swap(data_, other.data_);
        std::swap(count_, other.count_);
        std::swap(capacity_, other.capacity_);
        other.pop_all();

        return *this;
    }

    template <typename element>
    inline size_t Array<element>::size() const
    {
        return count_;
    }

    template <typename element>
    inline size_t Array<element>::capacity() const
    {
        return capacity_;
    }

    template <typename element>
    void Array<element>::print(std::ostream &stream) const
    {
        stream << PRINT_START;

        for (size_t i = 0; i < count_; ++i)
        {
            stream << access(i);

            if (i != count_ - 1)
            {
                stream << PRINT_SEPERATOR;
            }
        }

        stream << PRINT_END;
    }

    template <typename element>
    std::ostream &operator<<(std::ostream &stream, const Array<element> &array)
    {
        array.print(stream);
        return stream;
    }

    template <typename element>
    void Array<element>::add_block_()
    {
        void *ptr = malloc(sizeof(element) * block_size_);

        if (ptr == nullptr)
        {
            throw std::bad_alloc();
        }

        try
        {
            data_.push_back((element *)ptr);
        }
        catch (...)
        {
            std::free(ptr);
            throw;
        }

        capacity_ += block_size_;
    }

    template <typename element>
    void Array<element>::remove_block_()
    {
        if (data_.empty())
        {
            return;
        }
        std::free(data_.back());
        data_.pop_back();
        capacity_ -= block_size_;
    }

    template <typename element>
    void Array<element>::push_back(const element &item)
    {
        if (capacity_ == count_)
        {
            add_block_();
        }

        try
        {
            new (&data_.back()[count_ % block_size_]) element(item);
        }
        catch (...)
        {
            if (capacity_ - block_size_ == count_)
            {
                remove_block_();
            }
            throw;
        }

        ++count_;
    }

    template <typename element>
    void Array<element>::push_back(element &&item)
    {
        if (capacity_ == count_)
        {
            add_block_();
        }

        try
        {
            new (&data_.back()[count_ % block_size_]) element(std::move(item));
        }
        catch (...)
        {
            if (capacity_ - block_size_ == count_)
            {
                remove_block_();
            }
            throw;
        }

        ++count_;
    }

    template <typename element>
    void Array<element>::pop_back()
    {

#ifdef __DEBUG__
        if (count_ == 0)
        {
            throw std::invalid_argument("Empty array");
        }
#endif

        try
        {
            (data_.back()[(count_ - 1) % block_size_]).~element();
        }
        catch (...)
        {
            throw std::bad_alloc();
        }

        --count_;
        if (count_ % block_size_ == 0)
        {
            remove_block_();
        }
    }

    template <typename element>
    inline element &Array<element>::access(size_t index)
    {
#ifdef __DEBUG__
        if (index >= count_)
        {
            throw std::out_of_range("Invalid index");
        }
#endif
        return data_[index / block_size_][index % block_size_];
    }

    template <typename element>
    inline const element &Array<element>::access(size_t index) const
    {
#ifdef __DEBUG__
        if (index >= count_)
        {
            throw std::out_of_range("Invalid index");
        }
#endif
        return data_[index / block_size_][index % block_size_];
    }

    template <typename element>
    inline void Array<element>::pop_items(size_t amount)
    {
        for (size_t i = 0; i < amount; ++i)
        {
            pop_back();
        }
    }

    template <typename element>
    inline void Array<element>::pop_all()
    {
        pop_items(count_);
    }

    template <typename element>
    inline void Array<element>::push_array(const Array<element> &other)
    {
        size_t i;
        try
        {
            for (i = 0; i < other.size(); ++i)
            {
                push_back(other[i]);
            }
        }
        catch (...)
        {
            pop_items(i);
            throw;
        }
    }

    template <typename element>
    element &Array<element>::at(size_t index)
    {
        return access(index);
    }

    template <typename element>
    const element &Array<element>::at(size_t index) const
    {
        return access(index);
    }

    template <typename element>
    element &Array<element>::operator[](size_t index)
    {
        return access(index);
    }

    template <typename element>
    const element &Array<element>::operator[](size_t index) const
    {
        return access(index);
    }

    template <typename element>
    template <bool constant>
    class Array<element>::iterator_base
    {
    private:
        friend class Array<element>;
        std::conditional_t<constant, const Array<element> *, Array<element> *> array_;
        size_t position_;

        iterator_base(std::conditional_t<constant, const Array<element> *, Array<element> *> array, size_t position) : array_(array), position_(position) {}

    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = std::conditional_t<constant, const element, element>;
        using pointer = std::conditional_t<constant, const element *, element *>;
        using reference = std::conditional_t<constant, const element &, element &>;
        using difference_type = std::ptrdiff_t;

        bool operator==(const iterator_base &other) const
        {
            return position_ == other.position_;
        }

        bool operator!=(const iterator_base &other) const
        {
            return !(*this == other);
        }

        iterator_base &operator++()
        {
            ++position_;
            return *this;
        }

        iterator_base operator++(int)
        {
            auto temp = *this;
            ++(*this);
            return temp;
        }

        reference operator*() const
        {
            return array_->at(position_);
        }

        pointer operator->() const
        {
            return &(**this);
        }

        operator iterator_base<true>() const
        {
            return iterator_base<true>(array_, position_);
        }

        iterator_base &operator--()
        {
            --position_;
            return *this;
        }

        iterator_base operator--(int)
        {
            auto temp = *this;
            --(*this);
            return temp;
        }

        iterator_base operator+(difference_type n) const
        {
            return iterator_base(array_, position_ + n);
        }

        iterator_base operator-(difference_type n) const
        {
            return iterator_base(array_, position_ - n);
        }

        difference_type operator-(const iterator_base &other) const
        {
            return this->position_ - other.position_;
        }

        iterator_base &operator+=(difference_type n)
        {
            position_ += n;
            return *this;
        }

        iterator_base &operator-=(difference_type n)
        {
            position_ -= n;
            return *this;
        }

        reference operator[](difference_type n) const
        {
            return array_->at(position_ + n);
        }

        bool operator<(const iterator_base &other) const
        {
            return this->position_ < other.position_;
        }

        bool operator<=(const iterator_base &other) const
        {
            return this->position_ <= other.position_;
        }

        bool operator>(const iterator_base &other) const
        {
            return this->position_ > other.position_;
        }

        bool operator>=(const iterator_base &other) const
        {
            return this->position_ >= other.position_;
        }
    };

    template <typename element, bool constant>
    typename Array<element>::iterator_base<constant> operator+(typename Array<element>::iterator_base<constant>::difference_type n, const typename Array<element>::iterator_base<constant> &it)
    {
        return it + n;
    }

}

#endif