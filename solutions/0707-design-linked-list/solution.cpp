#include <memory>

class MyLinkedList {
public:
    MyLinkedList() : head_(std::make_unique<Node>()) {}
    ~MyLinkedList() = default;
    MyLinkedList(const MyLinkedList&) = delete;
    auto operator=(const MyLinkedList&) -> MyLinkedList& = delete;
    MyLinkedList(MyLinkedList&&) = delete;
    auto operator=(MyLinkedList&&) -> MyLinkedList& = delete;

    [[nodiscard]] auto get(int index) const -> int {
        const Node* node = node_at(index);
        if (node == nullptr) {
            return -1;
        }

        return node->value;
    }

    void addAtHead(int val) {
        insert_after(head_.get(), val);
    }

    void addAtTail(int val) {
        Node* tail = head_.get();
        while (tail->next != nullptr) {
            tail = tail->next.get();
        }

        insert_after(tail, val);
    }

    void addAtIndex(int index, int val) {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the parameter order
        if (index < 0) {
            return;
        }

        Node* previous = node_before(index);
        if (previous == nullptr) {
            return;
        }

        insert_after(previous, val);
    }

    void deleteAtIndex(int index) {
        if (index < 0) {
            return;
        }

        Node* previous = node_before(index);
        if (previous == nullptr || previous->next == nullptr) {
            return;
        }

        previous->next = std::move(previous->next->next);
    }

private:
    struct Node {
        int value = 0;
        std::unique_ptr<Node> next;
    };

    [[nodiscard]] auto node_at(int index) const -> const Node* {
        if (index < 0) {
            return nullptr;
        }

        const Node* current = head_->next.get();
        for (int step = 0; step < index && current != nullptr; ++step) {
            current = current->next.get();
        }

        return current;
    }

    // Returns the node immediately before position index, or nullptr when index exceeds the length.
    [[nodiscard]] auto node_before(int index) -> Node* {
        Node* current = head_.get();
        for (int step = 0; step < index; ++step) {
            if (current->next == nullptr) {
                return nullptr;
            }
            current = current->next.get();
        }

        return current;
    }

    static void insert_after(Node* target, int val) {
        auto node = std::make_unique<Node>();
        node->value = val;
        node->next = std::move(target->next);
        target->next = std::move(node);
    }

    std::unique_ptr<Node> head_;
};
