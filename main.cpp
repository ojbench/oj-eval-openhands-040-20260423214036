#include <iostream>
#include <memory>
#include <optional>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T value;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;

        Node(const T& val) : value(val), next(nullptr) {}
    };

    std::shared_ptr<Node> head;
    std::weak_ptr<Node> tail;
    size_t length;

public:
    class iterator {
    private:
        std::shared_ptr<Node> current;

    public:
        iterator(std::shared_ptr<Node> node) : current(node) {}

        T& operator*() {
            return current->value;
        }

        iterator operator++(int) {
            iterator temp = *this;
            current = current->next;
            return temp;
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }
    };

    DoublyLinkedList() : head(nullptr), length(0) {}

    bool empty() const {
        return length == 0;
    }

    size_t size() const {
        return length;
    }

    void push_front(const T& value) {
        auto new_node = std::make_shared<Node>(value);
        if (!head) {
            head = new_node;
            tail = new_node;
        } else {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        length++;
    }

    void push_back(const T& value) {
        auto new_node = std::make_shared<Node>(value);
        if (!head) {
            head = new_node;
            tail = new_node;
        } else {
            auto tail_ptr = tail.lock();
            if (tail_ptr) {
                tail_ptr->next = new_node;
                new_node->prev = tail_ptr;
                tail = new_node;
            }
        }
        length++;
    }

    std::optional<T> pop_front() {
        if (!head) {
            return std::nullopt;
        }
        T value = head->value;
        head = head->next;
        if (head) {
            head->prev.reset();
        } else {
            tail.reset();
        }
        length--;
        return value;
    }

    std::optional<T> pop_back() {
        if (empty()) {
            return std::nullopt;
        }
        auto tail_ptr = tail.lock();
        if (!tail_ptr) {
            return std::nullopt;
        }
        T value = tail_ptr->value;
        auto prev_ptr = tail_ptr->prev.lock();
        if (prev_ptr) {
            prev_ptr->next = nullptr;
            tail = prev_ptr;
        } else {
            head = nullptr;
            tail.reset();
        }
        length--;
        return value;
    }

    iterator begin() {
        return iterator(head);
    }

    iterator end() {
        return iterator(nullptr);
    }
};

int main() {
    // Test code can be added here
    DoublyLinkedList<int> list;
    
    // Read operations from stdin and process them
    std::string operation;
    while (std::cin >> operation) {
        if (operation == "push_front") {
            int value;
            std::cin >> value;
            list.push_front(value);
        } else if (operation == "push_back") {
            int value;
            std::cin >> value;
            list.push_back(value);
        } else if (operation == "pop_front") {
            auto result = list.pop_front();
            if (result) {
                std::cout << *result << std::endl;
            } else {
                std::cout << "empty" << std::endl;
            }
        } else if (operation == "pop_back") {
            auto result = list.pop_back();
            if (result) {
                std::cout << *result << std::endl;
            } else {
                std::cout << "empty" << std::endl;
            }
        } else if (operation == "size") {
            std::cout << list.size() << std::endl;
        } else if (operation == "empty") {
            std::cout << (list.empty() ? "true" : "false") << std::endl;
        } else if (operation == "print") {
            for (auto it = list.begin(); it != list.end(); it++) {
                std::cout << *it << " ";
            }
            std::cout << std::endl;
        }
    }
    
    return 0;
}
