// linked_list.h

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>
#include <initializer_list>

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prior;

        Node(const T& val): data(val), next(nullptr), prior(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t _size;
public:
    LinkedList() : head(nullptr), tail(nullptr), _size(0) {}

    // Initializer List Constructor
    LinkedList(std::initializer_list<T> list) : head(nullptr), tail(nullptr), _size(0) {
        for (const auto& item : list) push_back(item);
    }

    // Copy Constructor
    LinkedList(const LinkedList<T>& other) : head(nullptr), tail(nullptr), _size(0) {
        Node* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    // Move Constructor (O(1) - no allocation)
    LinkedList(LinkedList<T>&& other) noexcept : head(other.head), tail(other.tail), _size(other._size) {
        other.head = nullptr;
        other.tail = nullptr;
        other._size = 0;
    }

    // Copy-and-Swap Assignment Operator
    // This handles both Copy and Move assignment safely
    LinkedList<T>& operator=(LinkedList<T> temp) noexcept {
        std::swap(head, temp.head);
        std::swap(tail, temp.tail);
        std::swap(_size, temp._size);
        return *this;
    }

    ~LinkedList() { clear(); }

    bool empty() const {
        return head == nullptr && tail == nullptr;
    }

    size_t size() const {
        return _size;
    }

    void deleteList() const {

    }

    void push_front(const T& val) {
        Node* newNode = new Node(val);
        if (empty()) {
            tail = newNode;
        } else {
            head->prior = newNode;
        }
        newNode->next = head;
        head = newNode;
        _size++;
    }

    T& front() {
        if (empty()) throw std::out_of_range("List is empty!");
        
        return head->data;
    }

    void push_back(const T& val) {
        Node* newNode = new Node(val);
        if (empty()) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->prior = tail;
            tail->next = newNode;
            tail = newNode;
        }
        _size++;
    }

    T& back() {
        if (empty()) throw std::out_of_range("List is empty!");

        return tail->data;
    }

    T pop_front() {
        if (empty()) throw std::out_of_range("List is empty!");

        Node* temp = head;
        T val = temp->data;
        head = head->next;
        if (head) head->prior = nullptr;
        else tail = nullptr;
        delete temp;
        _size--;
        return val;
    }

    T pop_back() {
        if (empty()) throw std::out_of_range("List is empty!");
        Node* temp = tail;
        T val = temp->data;
        tail = tail->prior;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        _size--;
        return val;
    }

    const T& operator[](const size_t index) const {
        if (index >= _size) throw std::out_of_range("Index out of range!");

        if (index < _size / 2) {
            Node* current = head;
            for (size_t i = 0; i < index; ++i) {
                current = current->next;
            }

            return current->data;
        }

        Node* current = tail;
        for (size_t i = _size-1; i > index; --i) {
            current = current->prior;
        }

        return current->data;
    }

    void insert(const size_t index, const T& val) {
        if (index > _size) throw std::out_of_range("Index out of range!");

        if (index == 0) {
            push_front(val);
        } else if (index == _size) {
            push_back(val);
        } else if (index < _size / 2) {
            size_t i = 0;
            Node* currentNode = head;
            while (i < index) {
                currentNode = currentNode->next;
                i++;
            }
            Node* newNode = new Node(val);
            newNode->prior = currentNode->prior;
            newNode->next = currentNode;
            currentNode->prior = newNode;
            newNode->prior->next = newNode;
            _size++;
        } else {
            size_t i = _size-1;
            Node* currentNode = tail;
            while (i > index) {
                currentNode = currentNode->prior;
                i--;
            }
            Node* newNode = new Node(val);
            newNode->prior = currentNode->prior;
            newNode->next = currentNode;
            currentNode->prior = newNode;
            newNode->prior->next = newNode;
            _size++;
        }
    }

    void remove_helper(const Node* currentNode) {
        currentNode->next->prior = currentNode->prior;
        currentNode->prior->next = currentNode->next;
        _size--;
        delete currentNode;
    }

    void remove(const size_t index) {
        if (index >= _size) throw std::out_of_range("Index out of range!");

        if (index == 0) {
            pop_front();
        } else if (index == _size - 1) {
            pop_back();
        } else if (index < _size / 2) {
            size_t i = 0;
            Node* currentNode = head;
            while (i < index) {
                currentNode = currentNode->next;
                i++;
            }
            remove_helper(currentNode);
        } else {
            size_t i = _size-1;
            Node* currentNode = tail;
            while (i > index) {
                currentNode = currentNode->prior;
                i--;
            }
            remove_helper(currentNode);
        }
    }

    bool remove_value(const T& val) {
        Node* currentNode = head;
        bool removed = false;
        while (currentNode != nullptr) {
            Node* nextNode = currentNode->next;

            if (currentNode->data == val) {
                if (currentNode == head) {
                    pop_front();
                } else if (currentNode == tail) {
                    pop_back();
                } else {
                    remove_helper(currentNode);
                }
                removed = true;
            }
            
            currentNode = nextNode;
        }
        return removed;
    }

    bool contains(const T& val) {
        Node* currentNode = head;
        bool present = false;
        while (currentNode != nullptr) {
            if (currentNode->data == val) {
                return true;
            }
            currentNode = currentNode->next;
        }
        return present;
    }

    int find(const T& val) {
        Node* currentNode = head;
        int i = 0;

        while (currentNode != nullptr) {
            if (currentNode->data == val) {
                return i;
            }
            currentNode = currentNode->next;
            i++;
        }

        return -1;
    }

    void clear() {
        while (head != nullptr) {
            pop_front();
        }
    }
    
    void reverse() {
        Node* next = head;
        head = tail;
        tail = next;
        while (next != nullptr) {
            Node* temp = next->next;
            next->next = next->prior;
            next->prior = temp;
            next = temp;
        }
    }
    
    template <typename PointerType, typename ReferenceType>
    class Iterator {
    private:
        PointerType current;

    public:
        Iterator(PointerType node) : current(node) {}

        // * operator (Dereference)
        ReferenceType operator*() { return current->data; }

        // ++ operator (Prefix increment)
        Iterator& operator++() {
            if (current) current = current->next;
            return *this;
        }

        // != operator (Comparison)
        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }
    };

    // Methods for the LinkedList
    using iterator = Iterator<Node*, T&>;
    iterator begin() { return iterator(head); }
    iterator end() { return iterator(nullptr); }

    using const_iterator = Iterator<const Node*, const T&>;
    const_iterator begin() const { return const_iterator(head); }
    const_iterator end() const { return const_iterator(nullptr); }
};

#endif