#include <iostream>

using namespace std;

class node {
   public:
    int val;
    node* next;

    node(int _val = 0) : val(_val) { next = nullptr; }
};

class linked_list {
   public:
    node* head;
    node* tail;

    linked_list() {
        head = nullptr;
        tail = nullptr;
    }

    linked_list(int n) : linked_list() { add(n); }

    void add(node* addedNode) {
        if (head == nullptr) {
            head = addedNode;
            tail = addedNode;
        } else {
            tail->next = addedNode;
            tail = addedNode;
        }
    }

    void add(int n) {
        int temp;
        for (int i = 0; i < n; ++i) {
            cin >> temp;
            node* newNode = new node(temp);

            add(newNode);
        }
    }

    void swap(node* x, node* y, node* prevX, node* prevY) {
        if (prevX != nullptr) {
            prevX->next = y;
        } else {
            head = y;
        }

        if (prevY != nullptr) {
            prevY->next = x;
        } else
            head = x;

        node* temp = x->next;
        x->next = y->next;
        y->next = temp;
    }

    // Swap prevX->next, prevY->next va currX->next, currY->next
    void swap(int x, int y) {
        if (head == nullptr) return;

        if (head->next == nullptr) return;

        // Find x
        node* prevX = nullptr;
        node* currX = head;

        while (currX->val != x) {
            prevX = currX;
            currX = currX->next;
        }

        if (currX == nullptr) {
            cout << "Khong tim thay x = " << x << " trong linked list.\n";
            return;
        }

        // Find y
        node* prevY = nullptr;
        node* currY = head;

        while (currY->val != y) {
            prevY = currY;
            currY = currY->next;
        }

        if (currY == nullptr) {
            cout << "Khong tim thay y = " << y << " trong linked list.\n";
            return;
        }

        swap(currX, currY, prevX, prevY);
    }

    void insertionSort(bool asc = true) {
        if (this->head == NULL) return;

        linked_list sorted;

        sorted.head = sorted.tail = this->head;
        node* curr = this->head->next;
        sorted.head->next = nullptr;

        node* prev = nullptr;
        node* sortedPtr;
        node* temp;

        while (curr != nullptr) {
            sortedPtr = sorted.head;

            // iterate through sorted list
            while (sortedPtr != nullptr) {
                if (asc) {
                    if (sortedPtr->val <= curr->val) {
                        prev = sortedPtr;
                        sortedPtr = sortedPtr->next;
                    } else
                        break;
                } else {
                    if (sortedPtr->val >= curr->val) {
                        prev = sortedPtr;
                        sortedPtr = sortedPtr->next;
                    } else
                        break;
                }
            }

            // If we stop at head
            if (!prev) {
                // new head
                prev = curr;
                curr = curr->next;

                prev->next = sorted.head;
                sorted.head = prev;
            }
            // If we stop at tail
            else if (sortedPtr == nullptr) {
                temp = curr;
                curr = curr->next;
                prev->next = temp;
                temp->next = nullptr;

                sorted.tail = temp;
            } else {
                temp = curr;
                curr = curr->next;

                temp->next = sortedPtr;

                prev->next = temp;
            }

            prev = nullptr;
        }

        this->head = sorted.head;
        this->tail = sorted.tail;
    }

    node* mergeSort(node* start, bool asc) {
        if (head == nullptr || head->next == nullptr) return head;
        node* slow = head;
        node* fast = head->next;

        node* newHead = nullptr;
        node* newTail = nullptr;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        node* secondHalf = slow->next;
        slow->next = nullptr;
        secondHalf = mergeSort(secondHalf, true);
        slow = mergeSort(slow, true);

        node* temp;
        while (slow && secondHalf) {
            if (asc) {
                if (slow->val <= secondHalf->val) {
                    temp = slow;
                    slow = slow->next;
                } else {
                    temp = secondHalf;
                    secondHalf = secondHalf->next;
                }
            } else {
                if (slow->val >= secondHalf->val) {
                    temp = slow;
                    slow = slow->next;
                } else {
                    temp = secondHalf;
                    secondHalf = secondHalf->next;
                }
            }

            temp->next = nullptr;
            if (!newHead) {
                newHead = temp;
                newTail = temp;
            } else {
                newTail->next = temp;
                newTail = temp;
            }
        }

        return newHead;
    }

    void print() {
        node* curr = head;

        while (curr != nullptr) {
            cout << curr->val << " ";
            curr = curr->next;
        }
    }
};

int main() {
    int n;
    cin >> n;

    linked_list list(n);

    list.insertionSort();

    list.print();

    return 0;
}
