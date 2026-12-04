#ifndef LIST_H
#define LIST_H

#include <cstddef>
#include <stdexcept>

// 单链表模板：只负责链接结点，不负责释放 T 指向的对象。
// 对 T = Account* 而言，结点里存的是指针，账户对象仍由外部 new/delete。
template <class T>
class LinkedList {
public:
    LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}
    ~LinkedList() { clear(); }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void add(const T& value) {
        Node* node = new Node(value);
        if (tail_ == nullptr) {
            head_ = node;
        } else {
            tail_->next = node;
        }
        tail_ = node;
        ++size_;
    }

    std::size_t size() const { return size_; }

    T& operator[](std::size_t index) {
        return nodeAt(index)->data;
    }

    const T& operator[](std::size_t index) const {
        return nodeAt(index)->data;
    }

    void removeAt(std::size_t index) {
        Node* previous = nullptr;
        Node* current = head_;
        for (std::size_t i = 0; i < index; ++i) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) {
            throw std::out_of_range("LinkedList::removeAt");
        }
        if (previous == nullptr) {
            head_ = current->next;   // 删除的是头结点
        } else {
            previous->next = current->next;
        }
        if (current == tail_) {
            tail_ = previous;        // 删除的是尾结点，尾指针回退
        }
        delete current;              // 只删结点，不删结点里的 Account*
        --size_;
    }

private:
    struct Node {
        explicit Node(const T& value) : data(value), next(nullptr) {}
        T data;
        Node* next;
    };

    Node* nodeAt(std::size_t index) const {
        Node* current = head_;
        for (std::size_t i = 0; i < index && current != nullptr; ++i) {
            current = current->next;
        }
        if (current == nullptr) {
            throw std::out_of_range("LinkedList::operator[]");
        }
        return current;
    }

    void clear() {
        Node* current = head_;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }

    Node* head_;
    Node* tail_;
    std::size_t size_;
};

#endif // LIST_H
