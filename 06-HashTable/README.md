# Hash table

## I. Tính chất

### 1. Overview

Hash table là một cấu trúc dữ liệu được sử dụng để thêm, xóa dữ liệu và tìm kiếm chúng một cách nhanh chóng.

Mỗi entry trong table là 1 cặp key-value. Để tìm được index trong table, key sẽ được xử lí bằng một hash function, mà 
kết quả của function ấy trả về chính là index của entry trong table.

### 2. Load factor

Một hash table sẽ có 2 stats:

- `m`: Table size.

- `n`: The number of elements that the table is keeping.

$$\text{LoadFactor} = n \div m$$

Load factor càng cao thì thời gian tìm kiếm càng lâu và dễ xảy ra đụng độ (collision).

### 3. Hash function

Một hash fucntion được xem là tối ưu khi các keys được "distributed evenly" trên toàn bộ array, giúp giảm thiểu collision
và thời gian tìm kiếm.

Có 2 kiểu hash function:

1. Hashing by division

Chúng ta ánh xạ key tới một vị trí trên array bằng cách sử dụng phép modulo:

$$h(k) \equiv k \bmod \text{table\_size}$$

2. Hashing by multiplication

Công thức như sau:

$$h(k) = \lfloor m \times (k \times c \bmod 1) \rfloor$$

Cụ thể, ta lấy key nhân với `c` (0 < `c` < 1), lấy phần thập phân (mod 1), rồi nhân với kích thước table (`m`).

### 4. Collision

Collision xảy ra khi có từ 2 key trở lên cùng trỏ vào 1 index.

#### Các nhóm phương pháp giải quyết đụng độ

1. Separate Chaining

Các phần tử bị băm cùng index sẽ được gom lại thành 1 linked list.
Lúc này, mỗi phần tử trên bảng băm cần có thêm thuộc tính `next` để nối đến phần tử kế tiếp bị xung đột.

Phương pháp mà chúng ta chủ yếu học ở môn này là Direct Chaining.

- Lợi: Kích thước linh hoạt, khi ta có thể nối tiếp các phần tử đụng độ.

- Hại: Tốc độ truy xuất hạn chế khi bảng lớn.

2. Open Addressing

Khi thêm mới phần tử mà gặp đụng độ, ta sẽ rehash cho đến khi gặp index trống.

Các phương pháp mà chúng ta học ở môn này gồm:

- Linear probing

$$H(\text{key}, i) = (h(\text{key}) + i) \bmod m$$

<br>

i là số lần băm lại.

- Quadratic probing

$$H(\text{key}, i) = (h(\text{key}) + i^2) \bmod m$$

- Double hashing

$$H(\text{key}, i) = (h_1(\text{key}) + i \cdot h_2(\text{key})) \bmod m$$

Điểm lợi và hại của Open Addressing ngược với Separate Chaining:

- Lợi: Tốc độ truy xuất nhanh.

- Hại: Kích thước bảng là cố định, nên không linh hoạt.

> Lưu ý: Ta thường cố định tỉ lệ n/m sao cho không gây quá tải, vì phương pháp này không thể mở rộng bộ nhớ như Direct Chaining.

### 5. Độ phức tạp

Các thao tác như thêm, xóa, tìm kiếm đều có độ phức tạp thời gian trung bình là O(1). Tuy nhiên, trong trường hợp xấu nhất,
độ phức tạp thời gian sẽ là O(n), với `n` chính là số lượng phần tử mà table đang có.

---

## II. Cài đặt

### Separated chaining (Direct chaining)

```cpp
#include <iostream>
#include <vector>

using namespace std;

class node {
   public:
    int val;
    node* next;

    node(int _val) : val(_val), next(nullptr) {}
};

class linked_list {
   public:
    node* head;

    linked_list() : head(nullptr) {}

    bool addTail(int val) {
        if (!head) {
            this->head = new node(val);

        } else {
            node* curr = this->head;
            node* prev = nullptr;

            while (curr) {
                if (curr->val == val) return false;

                prev = curr;
                curr = curr->next;
            }

            prev->next = new node(val);
        }

        return true;
    }

    bool deleteNode(int val) {
        node* prev = nullptr;
        node* curr = head;

        while (curr) {
            if (curr->val == val) {
                node* temp;
                if (prev == nullptr) {
                    temp = head->next;
                    delete head;
                    head = temp;
                } else {
                    node* temp = curr;

                    prev->next = temp->next;

                    delete temp;
                }

                return true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        return false;
    }
};

class hashTable {
   public:
    int m;
    vector<linked_list> table;

    hashTable(int _m) {
        if (_m < 1)
            m = 1;

        else
            m = _m;

        table.resize(m);
    }

    ~hashTable() {
        for (int i = 0; i < m; ++i) {
            node* curr = table[i].head;

            node* prev = nullptr;
            while (curr) {
                prev = curr;
                curr = curr->next;
                delete prev;
            }
        }
    }

	//Hàm băm
    int HF(int ind) { return ind % m; }

    bool insertTable(int val) {
        int ind = HF(val); // Băm index 

        return table[ind].addTail(val);
    }

    void printTable() {
        cout << '\n';
        // Dò từng linked list trong table
        for (int i = 0; i < m; ++i) {
            node* curr = table[i].head;

            while (curr) {
                cout << curr->val << ' ';
                curr = curr->next;
            }

            cout << "\n\n";
        }
    }

    bool deleteEntry(int val) {
        int ind = HF(val);

        return table[ind].deleteNode(val);
    }
};

int main() {
    int m;
    int n;
    cin >> m >> n;

    hashTable ht(m);

    int inp;
    for (int i = 0; i < n; ++i) {
        cin >> inp;

        ht.insertTable(inp);
    }

    ht.printTable();

    int p;
    cin >> p;
    for (int i = 0; i < p; ++i) {
        cin >> inp;
        ht.deleteEntry(inp);
        ht.printTable();
    }

    return 0;
}

```

### Open addressing

```cpp
#include <iostream>
#include <vector>
using namespace std;

#define LIMIT 0.7
#define EMPTY 0
#define DELETED -1
#define OCCUPIED 1

class hashTable {
   public:
    int n;
    int m;
    vector<int> table;
    vector<int> state;

    hashTable(int _m) : n(0) {
        if (_m < 1)
            m = 1;

        else
            m = _m;

        table.resize(m);
        state.assign(m, EMPTY);
    }

    // HF - Linear probing
    int HF_linear(int val, int i) { return ((val % m) + i) % m; }
    // HF - Quadratic probing
    int HF_quad(int val, int i) { return ((val % m) + i * i) % m; }

    bool insertTable(int val) {
    	//Kiểm tra load factor của hash table
        if ((float)(n + 1) / m > LIMIT) return false;

        ++n;

        int key = HF_linear(val, 0);
        int h = key;

        int i = 1;

		// Băm lại khi chưa tìm được entry có thể insert
        while (state[h] != DELETED && state[h] != EMPTY) {
            h = HF_linear(key, i++);
        }

        table[h] = val;
        state[h] = OCCUPIED;

        return true;
    }

    bool deleteEntry(int val) {
        if (n == 0) return false;

        int key = HF_linear(val, 0);
        int h = key;

        int i = 1;

		// Nếu chưa OCCUPIED: Có thể entry đã bị xóa (DELETED), hoặc chưa từng được thêm vào (EMPTY)
		// Nếu OCCUPIED: Cần so sánh giá trị table[h] == val hay không
        while (state[h] != OCCUPIED || table[h] != val) {
            if (state[h] == EMPTY) return false;

            h = HF_linear(key, i++);
        }

        state[h] = DELETED;

        --n;

        return true;
    }

    void printTable() {
        for (int i = 0; i < m; ++i) {
            if (state[i] == OCCUPIED) cout << table[i] << ' ';
        }

        cout << "\n\n";
    }
};

int main() {
    int m, n;

    cin >> m >> n;

    hashTable ht(m);

    int inp;
    for (int i = 0; i < n; ++i) {
        cin >> inp;

        ht.insertTable(inp);
    }

    ht.printTable();

    int p;
    cin >> p;

    for (int i = 0; i < p; ++i) {
        cin >> inp;

        ht.deleteEntry(inp);

        ht.printTable();
    }

    return 0;
}

```

---

## III. STL

Thư viện hash table có sẵn trong C++ là `unordered_map`

### Cài đặt

```cpp
#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    unordered_map<int, string> um = {{1, "GG"}, {2, "EZ"}, {3, "WP"}};

    for (auto i : um) {
        cout << i.first << " " << i.second << '\n';
    }

    return 0;
}
```

### Một số thao tác thường sử dụng 

#### `insert()`

```cpp
#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    unordered_map<int, string> um = {{1, "GG"}, {2, "EZ"}, {3, "WP"}};

	um.insert({4, "Wow"});
	um.insert({1, "Damn"}); // Vì trùng key, nên sẽ không insert phần tử 

    for (auto i : um) {
        cout << i.first << " " << i.second << '\n';
    }

    return 0;
}
```

#### `at()`

Đây là hàm dùng để truy cập phần tử trong hash table. Prototype của hàm này như sau:

```cpp
T& at( const Key& key );
```

Nó sẽ return tham chiếu tới Value mà Key trỏ tới.

Khi truy cập phần tử, NÊN dùng hàm này thay cho toán tử `[]`, vì toán tử `[]` sẽ tự động tạo Value mặc định tại Key nếu Key trước đó 
không có phần tử nào, sau đó return cho chúng ta.

```cpp
#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    unordered_map<int, string> um = {{1, "GG"}, {2, "EZ"}, {3, "WP"}};

    cout << um.at(2);  // EZ
    // cout << '\n' << um.at(4); //std::out_of_range
    cout << '\n' << um[4];  // Trả về chuỗi rỗng

    return 0;
}
```

#### Update elements

Ở đây ta sử dụng toán tử `[]` để cập nhật Value.

Như đã đề cập trước đó, nếu tại Key X mà chưa từng có Value, nó sẽ tạo mới tại key X ấy. Đây là một tính chất vô cùng phù hợp 
để áp dụng vô các bài toán như đếm số lần xuất hiện của Value, v.v.

```cpp
#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    unordered_map<int, int> um;
    vector<int> arr;

    int n;
    cin >> n;

    int inp;
    for (int i = 0; i < n; ++i) {
        cin >> inp;
        arr.push_back(inp);
    }

    // Value = số lần xuất hiện trong arr
    for (auto& x : arr) {
        um[x]++;
    }

    // Đếm số lần xuất hiện của số 3 và số 6
    auto it_3 = um.find(3);
    if (it_3 == um.end()) {
        cout << "3 : " << 0;
    } else {
        cout << "3 : " << it_3->second;
    }

    cout << '\n';
    auto it_6 = um.find(6);
    if (it_6 == um.end()) {
        cout << "6 : " << 0;
    } else {
        cout << "6 : " << it_6->second;
    }

    return 0;
}
```

#### `find()`

Prototype:

```cpp
iterator find( const Key& key );
```

Hàm này return một iterator, nên ta cần dùng operator `->` để truy cập Key và Value.

Cách dùng như code minh họa ở phần `Update element`: Truyền tham số là Key cần tìm value.

- Nếu tồn tại Value: Trả về iterator là cặp Key - Value cần tìm.

- Nếu không tồn tại Value: Trả về iterator `end()`. Cứ xem cái này là `nullptr` cũng được (nhưng không được phép so sánh với `nullptr` nhé).

#### Traverse

```cpp
for(const auto& i = um.begin(); i != um.end(); i++){
	//....
}
```

#### `erase()`

Có 2 kiểu dùng hàm này:

1. Truyền Key:

```cpp
size_type erase( const Key& key );
```

Trả về số lượng phần tử đã xóa (0 hoặc 1).

2. Truyền iterator:

```cpp
iterator erase( iterator pos );
```
