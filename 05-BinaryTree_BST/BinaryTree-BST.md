# Binary Tree - Binary Search Tree (BST)

## 1. Tính chất

### Binary Tree

Cây nhị phân là cấu trúc dữ liệu, bao gồm các node có liên kết với nhau.

Mỗi node chứa các dữ liệu sau:

- Giá trị và node lưu giữ;

- Node con bên trái và node con bên phải (không nhất thiết phải có).

### BST

Đây là cây nhị phân (không nhất thiết phải hoàn chỉnh). Với mỗi node N bất kì:

- Node con bên trái (nếu có) luôn có giá trị bé hơn node N.

- Node con bên phải (nếu có) luôn có giá trị lớn hơn node N.

Từ đây suy ra:

- Cây con bên trái (nếu có) luôn chứa các giá trị bé hơn N.

- Cây con bên phải (nếu có) luôn chứa các giá trị lớn hơn N.

<br>

## 2. Cài đặt

```cpp
class node{
public:
	int val;
	node *left;
	node *right;

	//Constructor
	node(int _val): val(_val){
		left = right = nullptr;
	}	
};
```

<br>

## 3. Các thao tác đặc trưng

### Duyệt cây (áp dụng cho cây nhị phân nói chung)

#### Inorder (LNR)

##### Thuật toán

Bắt đầu từ root, ta in toàn bộ cây bên trái (left) của root, sau đó in root và cuối cùng là in toàn bộ cây bên phải (right) của root.

Ta sử dụng cấu trúc dữ liệu Stack để thực hiện duyệt:

1. Đặt biến `node *curr = root`;

2. Thực hiện vòng lặp while với điều kiện `curr` khác `nullptr` HOẶC Stack khác rỗng;

- Tiếp tục lồng thêm 1 vòng lặp while, lần này là điều kiện `curr != nullptr`. Mỗi lần lặp, ta push `curr`, rồi gán `curr` bằng
node trái `left` của chính nó.

- Hết vòng lặp while trên, ta in giá trị của node tại `top` của stack, rồi `pop`.

- Chuyển `curr` sang `right` của chính nó.

##### Code

```cpp
void LNR(node *root)
{
	if(!root) return;

	stack<node*> s;

	node *curr = root;

	while(curr || !s.empty()){
		while(curr){
			s.push(curr);
			curr = curr->left;
		}

		curr = s.top();
		cout << curr->val << " ";
		s.pop();

		curr = curr->right;
	}
	
}

```

Nếu thuật toán đúng, ta sẽ có output là các số trong BST có thứ tự tăng dần.

<br>

#### Preorder (NLR)

##### Thuật toán

1. Lần lượt đẩy `root->right` và `root->left` (nếu có), rồi đẩy `root` vào stack;

2. Chạy vòng lặp `while` với điều kiện stack không rỗng;

- Ở mỗi lần lặp, top và pop stack, rồi in `val` của node vừa được top;

- Push lần lượt `right` và `left` của node này (nếu có)

##### Code

```cpp
void NLR(node *root)
{
	if(!root) return;

	stack<node*> s;

	if(root->right){
		s.push(root->right);
	}
	if(root->left){
		s.push(root->left);
	}
	s.push(root);

	node *curr;
	while(!s.empty()){
		curr = s.top();
		s.pop();

		cout << curr->val << " ";

		if(curr->right){
			s.push(curr->right);
		}
		if(curr->left){
			s.push(curr->left);
		}
	}
}
```

<br>

#### Postorder (LRN)

##### Thuật toán

Vì node bất kì luôn được xử lí cuối sau khi đã xử lí cây con trái và phải của nó, nên ta cần đảm bảo sao cho 
thuật toán không duyệt lại node con, tránh lặp vô tận.

1. Setup stack, vòng lặp while giống Inorder; tạo thêm 1 biến `node *lastVisited = nullptr` lưu node vừa được
pop;

2. Thực hiện vòng lặp while;

- Push liên tục node trái cho đến khi gặp `nullptr`;

- Xét node ở top của stack. Nếu node này có con phải và con phải này không phải là node vừa được duyệt (`lastVisited`),
ta di chuyển sang node này; ngược lại, ta  in `val`, set `lastVisited` thành node này rồi pop.

##### Code

```cpp

void LRN(node *root)
{
	if(!root) return;

	stack<node*> s;

	node *curr = root;
	node *lastVisited = nullptr;

	while(curr || !s.empty()){
		while(curr){
			s.push(curr);
			curr = curr->left;
		}

		curr = s.top()->right;

		if(curr->right && curr->right != lastVisited){
			curr = curr->right;
		}
		else{
			cout << s.top()->val << " ";
			lastVisited = s.top();
			s.pop();
		}
	}
}

```

---

### In cây theo tầng (áp dụng với cây nhị phân nói chung)

#### Thuật toán

Ở đây ta sử dụng cấu trúc dữ liệu Queue.

1. Push `root` vào Queue, rồi đặt biến `int size = 1` (tầng của `root` chỉ có 1 node, là chính nó);

2. Thực hiện vòng lặp while với điều kiện Queue không rỗng;

- Tạo vòng lặp `for`, với biến đếm chạy từ 0 tới `size - 1` (duyệt số lượng node bằng với số lượng tại tầng hiện tại);

- Mỗi lần lặp `for`, ta in `val` của node tại front. Lần lượt push `left` và `right` của node này vào Queue, rồi 
pop node này;

- Khi biến đếm chạm `size - 1`, ta xuống dòng, rồi update `size` thành size của Queue hiện thời.

#### Code

```cpp
void PrintTree(node *root)
{
	if(!root) return;

	queue<node*> q;

	q.push(root);

	int size =  1;
	node *curr;

	while(!q.empty()){
		for(int i = 0; i < size; ++i){
			curr = q.front();
			cout << curr->val << " ";

			if(curr->left) q.push(curr->left);
			if(curr->right) q.push(curr->right);

			q.pop();
		}

		lvl = q.size();
	}
}

```

---

### Level of a Node in Binary Tree (cây nhị phân nói chung)

#### Mô tả bài toán

Cho một cây nhị phân và một giá trị X. Tìm level của node chứa giá trị X này trên cây. 

Nếu không tìm thấy giá trị này trên cây, trả về -1. Level tại node root được tính là 1.

#### Thuật toán

Cách giải quyết tương đối giống với bài toán "In cây theo tầng".

1. Khởi tạo biến `int lvl = 1` (tầng hiện tại), `int size = 1` (số node tại tầng hiện tại); push `root` vào Queue;

2. Setup vòng lặp while và for tương tự "In cây theo tầng";

- Ở vòng lặp for, dò từng node tại tầng `lvl`. Nếu gặp node có giá trị bằng X, return `lvl`; nếu không,
 ta push `left` và `right` (theo thứ tự nào cũng được) của node hiện thời.

- Sau vòng lặp for kết thúc, ta biết được rằng tầng hiện tại `lvl` không có X. Ta tăng `lvl` thêm 1, rồi update `size`.

3. Nếu vòng lặp `while` kết thúc, điều đó cho thấy không tồn tại X trong cây. Ta return -1.

#### Code

```cpp
int getLevel(node *root, int n)
{
	if(!root) return -1;

	queue<node*> q;
	q.push(root);

	int lvl = 1;
	int size = 1;

	node *curr;
	while(!q.empty()){
		for(int i = 0; i < size; ++i){
			curr = q.front();
			q.pop();
		
			if(curr->val == n) return lvl;

			if(curr->left) q.push(curr->left);
			if(curr->right) q.push(curr->right);
		}

		++lvl;
		size = q.size();
	}

	return -1;
}
```

---

### Độ sâu (chiều cao) của cây nhị phân

#### Mô tả bài toán

Cho root của một cây nhị phân.

Gọi độ sâu (chiều cao) của một cây nhị phân là số cạnh lớn nhất đi từ root tới node lá. Tìm độ sâu của cây.

#### Thuật toán

Ta sử dụng BFS cùng CTDL Queue.

1. Cho biến `depth` ban đầu là -1. Push root vào queue.

2. Setup vòng lặp while với điều kiện queue không rỗng. Khởi động vòng lặp, ta tăng `depth` thêm 1 và tính 
biến `size` = size của queue.

3. Tạo vòng lặp for bên trong vòng lặp while chính, chạy biến đếm từ 0 đến `size - 1`.

- Với mỗi node được duyệt, ta push các con của nó (nếu có), rồi pop chính nó ra khỏi queue.

4. Kết thúc vòng lặp while, ta return depth.  

#### Code

```cpp

int depthOfTree(node *root)
{
	if(!root) return -1;

	int depth = -1;

	queue<node*> q;
	q.push(root);
	int size;

	node *curr;
	while(!q.empty()){
		++depth;
		size = q.size();
	
		for(int i = 0; i < size; ++i){
			curr = q.front();
			q.pop();

			if(curr->left) q.push(curr->left);
			if(curr->right) q.push(curr->right);
		}
	}

	return depth;
}

```

---

### Kiểm tra xem cây nhị phân có phải BST hay không

