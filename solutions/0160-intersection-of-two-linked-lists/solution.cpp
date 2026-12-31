#include <cstddef>

namespace {

struct ScanState {
    ListNode* head_a;
    ListNode* head_b;
    ListNode* pointer_a;
    ListNode* pointer_b;
    ListNode* previous_a;
    ListNode* previous_b;
    ListNode* previous_a2;
    ListNode* previous_b2;
};

// Lockstep scan that also matches pairs shifted by one or two nodes, so equal
// and near-equal length lists resolve in this single pass.
auto find_in_lockstep(ScanState& state) -> ListNode* {
    while (state.pointer_a != nullptr && state.pointer_b != nullptr) {
        if (state.pointer_a == state.pointer_b || state.pointer_a == state.previous_b || state.pointer_a == state.previous_b2) {
            return state.pointer_a;
        }

        if (state.pointer_b == state.previous_a || state.pointer_b == state.previous_a2) {
            return state.pointer_b;
        }

        state.previous_a2 = state.previous_a;
        state.previous_b2 = state.previous_b;
        state.previous_a = state.pointer_a;
        state.previous_b = state.pointer_b;
        state.pointer_a = state.pointer_a->next;
        state.pointer_b = state.pointer_b->next;
    }

    return nullptr;
}

// Pairs straddling the exit point where the shorter list ran out.
auto find_at_exit_boundary(const ScanState& state) -> ListNode* {
    if (state.pointer_a == nullptr) {
        if (state.pointer_b == state.previous_a || state.pointer_b == state.previous_a2) {
            return state.pointer_b;
        }

        if (state.pointer_b->next == state.previous_a) {
            return state.pointer_b->next;
        }

        return nullptr;
    }

    if (state.pointer_a == state.previous_b || state.pointer_a == state.previous_b2) {
        return state.pointer_a;
    }

    if (state.pointer_a->next == state.previous_b) {
        return state.pointer_a->next;
    }

    return nullptr;
}

// Lengths differ by more than the scan window: finish the longer list while a
// lag pointer walks from its head to the length-difference offset, then scan
// the aligned pair of suffixes.
auto find_aligned_intersection(const ScanState& state) -> ListNode* {
    const bool a_exhausted = state.pointer_a == nullptr;
    ListNode* longer_pointer = a_exhausted ? state.pointer_b : state.pointer_a;
    ListNode* longer_head = a_exhausted ? state.head_b : state.head_a;
    ListNode* shorter_head = a_exhausted ? state.head_a : state.head_b;
    ListNode* shorter_tail = a_exhausted ? state.previous_a : state.previous_b;

    ListNode* lag_pointer = longer_head;

    while (longer_pointer->next != nullptr) {
        longer_pointer = longer_pointer->next;
        lag_pointer = lag_pointer->next;
    }

    lag_pointer = lag_pointer->next;

    // Distinct tails prove there is no intersection without another scan.
    if (longer_pointer != shorter_tail) {
        return nullptr;
    }

    ListNode* shorter_pointer = shorter_head;

    while (lag_pointer != shorter_pointer) {
        lag_pointer = lag_pointer->next;
        shorter_pointer = shorter_pointer->next;
    }

    return lag_pointer;
}

}  // namespace

class Solution {
public:
    auto getIntersectionNode(ListNode* head_a, ListNode* head_b) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (head_a == nullptr || head_b == nullptr) {
            return nullptr;
        }

        ScanState state{
            .head_a = head_a,
            .head_b = head_b,
            .pointer_a = head_a,
            .pointer_b = head_b,
            .previous_a = nullptr,
            .previous_b = nullptr,
            .previous_a2 = nullptr,
            .previous_b2 = nullptr,
        };

        if (ListNode* match = find_in_lockstep(state); match != nullptr) {
            return match;
        }

        if (state.pointer_a == nullptr && state.pointer_b == nullptr) {
            return nullptr;
        }

        if (ListNode* match = find_at_exit_boundary(state); match != nullptr) {
            return match;
        }

        return find_aligned_intersection(state);
    }
};
