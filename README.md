# IT003 - Cấu trúc dữ liệu và Giải thuật (Data Structures & Algorithms)

Kho lưu trữ ghi chú lý thuyết, sơ đồ minh họa và mã nguồn thực hành C++ cho môn **IT003** tại UIT.

## Cấu trúc thư mục

```text
IT003/
├── 01-search/                                     # Các thuật toán tìm kiếm
│   ├── README.md                                  # Lý thuyết Linear Search & Binary Search
│   └── iterative_binary_search.cpp                # Cài đặt Binary Search không đệ quy
├── 02-sort/                                       # Các thuật toán sắp xếp
│   ├── README.md                                  # Phân loại & lý thuyết Selection, Insertion, Quick, Merge, Heap Sort
│   └── quick_sort/
│       ├── note.xopp                              # Ghi chú viết tay (Xournal++) cho Quick Sort
│       ├── quick_sort_middle.cpp                  # Quick Sort chọn pivot ở giữa
│       ├── quick_sort_ij_begin.cpp                # Quick Sort với 2 con trỏ i, j từ đầu mảng (Lomuto)
│       └── quick_sort_first_lower_higher.cpp      # Quick Sort tìm phần tử đầu tiên nhỏ hơn/lớn hơn pivot
├── 03-linked-list/                                # Danh sách liên kết đơn (Singly Linked List)
│   ├── README.md                                  # Tổng quan tài liệu & mã nguồn Linked List
│   ├── assets/
│   │   ├── linked_list_swapping.pdf               # Minh họa thuật toán hoán đổi 2 node trong DSLK đơn
│   │   └── linked_list_swapping.xopp              # File gốc Xournal++
│   ├── insertion_sort_linked_list.cpp             # Sắp xếp chèn (Insertion Sort) trên DSLK đơn
│   └── selection_sort_linked_list.cpp             # Các thao tác cơ bản & Selection Sort trên DSLK đơn
├── 04-stack-queue/                                # Ngăn xếp & Hàng đợi (Stack & Queue)
│   ├── README.md                                  # Lý thuyết Stack, Queue và bài toán Infix/Postfix
│   └── infix_postfix/
│       ├── infix_to_postfix.cpp                   # Chuyển biểu thức trung tố (Infix) sang hậu tố (Postfix)
│       └── evaluate_postfix.cpp                   # Tính giá trị biểu thức hậu tố (Postfix)
├── 05-BinaryTree_BST/                             # Cây nhị phân & Cây nhị phân tìm kiếm (BST)
│   └── README.md                                  # Tính chất, duyệt cây và các thao tác trên Binary Tree/BST
└── 06-HashTable/                                  # Bảng băm (Hash Table)
    └── README.md                                  # Lý thuyết, cài đặt Separate Chaining/Open Addressing & unordered_map
```

## Mục lục

1. **[01 - Tìm kiếm (Search)](./01-search/README.md)**
   - Linear Search & Sentinel Linear Search
   - Binary Search ([`iterative_binary_search.cpp`](./01-search/iterative_binary_search.cpp))
2. **[02 - Sắp xếp (Sort)](./02-sort/README.md)**
   - Phân loại thuật toán sắp xếp (Online/Offline, Stable/Unstable, Internal/External)
   - Selection Sort & Insertion Sort
   - Quick Sort ([`quick_sort_middle.cpp`](./02-sort/quick_sort/quick_sort_middle.cpp), [`quick_sort_ij_begin.cpp`](./02-sort/quick_sort/quick_sort_ij_begin.cpp), [`quick_sort_first_lower_higher.cpp`](./02-sort/quick_sort/quick_sort_first_lower_higher.cpp))
   - Merge Sort (Top-down & Bottom-up)
   - Heap Sort
3. **[03 - Danh sách liên kết (Linked List)](./03-linked-list/README.md)**
   - Minh họa hoán đổi 2 node: [`linked_list_swapping.pdf`](./03-linked-list/assets/linked_list_swapping.pdf)
   - Selection Sort & thao tác cơ bản trên DSLK đơn: [`selection_sort_linked_list.cpp`](./03-linked-list/selection_sort_linked_list.cpp)
   - Insertion Sort trên DSLK đơn: [`insertion_sort_linked_list.cpp`](./03-linked-list/insertion_sort_linked_list.cpp)
4. **[04 - Ngăn xếp & Hàng đợi (Stack & Queue)](./04-stack-queue/README.md)**
   - Cài đặt Stack & Queue bằng Linked List
   - Chuyển đổi Infix sang Postfix: [`infix_to_postfix.cpp`](./04-stack-queue/infix_postfix/infix_to_postfix.cpp)
   - Tính giá trị biểu thức Postfix: [`evaluate_postfix.cpp`](./04-stack-queue/infix_postfix/evaluate_postfix.cpp)
5. **[05 - Cây nhị phân & BST (Binary Tree & Binary Search Tree)](./05-BinaryTree_BST/README.md)**
   - Tính chất và cài đặt node cho Binary Tree / BST
   - Duyệt cây không đệ quy bằng Stack: Inorder (LNR), Preorder (NLR), Postorder (LRN)
   - In cây theo tầng, tìm level của node, độ sâu (chiều cao) cây bằng BFS / Queue
   - Kiểm tra cây BST, tìm Successor/Predecessor và xóa node trong BST
6. **[06 - Bảng băm (Hash Table)](./06-HashTable/README.md)**
   - Tính chất, Load factor, hàm băm (Division & Multiplication) và độ phức tạp
   - Xử lý đụng độ: Separate Chaining (Direct Chaining) & Open Addressing (Linear probing, Quadratic probing, Double hashing)
   - Cài đặt Hash Table và sử dụng `unordered_map` trong C++ STL (`insert`, `at`, `find`, `erase`, cập nhật & duyệt phần tử)

## Biên dịch và chạy thử

```bash
g++ -std=c++17 -O2 <đường_dẫn_file.cpp> -o build/app && ./build/app
```
