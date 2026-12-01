
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {

        // Edge case: Empty list or only one node.
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        // STEP 1: Store the addresses of all nodes in a vector.
        // Time: O(n) - We visit every node exactly once.
        // Space: O(n) - We store n node pointers.
        vector<ListNode*> v;

        ListNode* curr = head;

        while (curr != nullptr) {
            v.push_back(curr);
            curr = curr->next;
        }

        int n = v.size();

        // STEP 2: Reverse complete groups of k nodes.
        // Time: O(n) overall - Each node participates in at most
        // one group reversal.
        // Space: O(1) auxiliary space for reverse().
        for (int i = 0; i + k <= n; i += k) {

            // reverse() reverses the half-open range [i, i+k).
            // Incomplete groups at the end are automatically skipped.
            reverse(v.begin() + i, v.begin() + i + k);
        }

        // STEP 3: Reconnect nodes according to the new vector order.
        // Time: O(n) - We update each node's next pointer once.
        for (int i = 0; i < n - 1; i++) {
            v[i]->next = v[i + 1];
        }

        // Last node must point to nullptr.
        // This also prevents an old link from creating a cycle.
        v[n - 1]->next = nullptr;

        // STEP 4: Return the new head.
        // The first pointer in the vector is now the new head.
        return v[0];
    }
};


// inplace reversal of k nodes

class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {

        // Edge case: No reversal needed.
        if (head == nullptr || k == 1) {
            return head;
        }

        // Dummy node handles reversal of the first group.
        ListNode dummy(0);
        dummy.next = head;

        // Points to the node immediately before the current group.
        ListNode* groupPrev = &dummy;

        while (true) {

            // STEP 1: Find the kth node of the current group.
            // Time: O(k) per group.
            ListNode* kth = groupPrev;

            for (int i = 0; i < k && kth != nullptr; i++) {
                kth = kth->next;
            }

            // Fewer than k nodes remain: do not reverse them.
            if (kth == nullptr) {
                break;
            }

            // STEP 2: Save the first node after the current group.
            // We need this boundary while reversing the group.
            ListNode* groupNext = kth->next;

            // STEP 3: Reverse exactly k nodes.
            // prev starts at groupNext so that the reversed
            // group's tail connects to the remaining list.
            ListNode* prev = groupNext;
            ListNode* curr = groupPrev->next;

            // Time: O(k) for this group.
            while (curr != groupNext) {

                ListNode* nextNode = curr->next;

                curr->next = prev;

                prev = curr;
                curr = nextNode;
            }

            // STEP 4: Reconnect the reversed group.
            // The old group start is now the new group tail.
            ListNode* groupStart = groupPrev->next;

            // kth is the new head of this group.
            groupPrev->next = kth;

            // Prepare for processing the next group.
            groupPrev = groupStart;
        }

        return dummy.next;
    }
};
