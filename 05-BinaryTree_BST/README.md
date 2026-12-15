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

1. Đẩy `root` vào stack;

2. Chạy vòng lặp `while` với điều kiện stack không rỗng;

- Ở mỗi lần lặp, top và pop stack, rồi in `val` của node vừa được top;

- Push lần lượt `right` và `left` của node này (nếu có)

##### Code

```cpp
void NLR(node *root)
{
	if(!root) return;

	stack<node*> s;
	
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

		node *peekNode = s.top();

		
		if(peekNode->right && peekNode->right != lastVisited){
			curr = peekNode->right;
		}
		// Khi luồng chạy quay ngược lại từ nhánh phải, biến lastVisited sẽ giúp
		//node cha biết node bên phải của mình đã được duyệt hay chưa
		else{ //lastVisited == peekNode->right
			cout << peekNode->val << " ";
			lastVisited = peekNode; //Lưu node vừa in ra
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

#### Thuật toán

Với bài toán này, ta sẽ xử lí theo hướng đệ quy.

Ở mỗi lần đệ quy, ta cần 3 tham số: Node cần xét, upper bound (giá trị của node phải bé hơn giá trị node này), 
lower bound (giá trị của node phải lớn hơn giá trị node này).

Nếu node cần xét là nullptr, ta return true.

Ta khởi đầu với `(root, nullptr, nullptr)`

- Vì upper bound và lower bound đều là nullptr, ta không xét thêm.

- Đệ quy xuống node con trái và phải. Node trái khi vào hàm sẽ có upper bound là `root` (node con bên trái phải bé 
hơn node cha); node phải khi vào hàm sẽ có lower bound là `root` (node con bên phải phải lớn hơn node cha).
Lấy kết quả của 2 hàm này làm giá trị trả về.

> Bài này còn có thể giải quyết theo hướng duyệt Inorder, vì dãy giá trị trả về của Inorder sẽ là dãy số tăng dần chặt (strict ascending order).
> Chỉ cần cây không phải là BST => Dãy trả về sẽ sai quy luật.

#### Code

```cpp
bool isBSTUtil(node *n, node *upper, node *lower)
{
	if(!n) return true;

	if(upper && n->val >= upper->val) return false;

	if(lower && n->val <= lower->val) return false;

	return isBSTUtil(n->left, n, lower) && isBSTUtil(n->right, upper, n);
}

bool isBST(node *root)
{
	if(!root) return false;

	return isBSTUtil(root, nullptr, nullptr);
}
```

---

### Successor và Predecessor

#### Mô tả bài toán

Cho `root` của 1 BST và giá trị X. Tìm successor và predecessor của node chứa giá trị X (bảo đảm X có trong cây).

- Predecessor (Pred) của X: giá trị lớn nhất nhỏ hơn X trong cây.

- Successor (Succ) của X: giá trị nhỏ nhất lớn hơn X trong cây.

#### Thuật toán

Điều chúng ta phải làm đầu tiên đó là tìm X trong cây. Cái này khá đơn giản nên sẽ không giải thích thêm.

Sau khi tìm thấy node X, dựa vào việc bạn muốn tìm successor hay predecessor mà ta sẽ rẽ nhánh khác nhau:

1. Tìm successor: 

- Rẽ phải, sau đó dò liên tục sang trái cho đến khi chạm node lá. Node này sẽ là successor của X.

- Trường hợp X không có con bên phải, successor của node X lúc này sẽ là node rẽ trái gần nhất (gọi là `cand`) so với X trên đường dò đến X trước đó.

- Nếu `cand` không tồn tại, điều đó chứng tỏ X là node lớn nhất trên cây (node lá trên nhánh ngoài cùng cây con phải). Vì thế, không tồn tại successor của X.

2. Tìm predecessor: Thực hiện ngược lại successor.

#### Code

```cpp
node* successor(node *root, int x)
{
	if(!root) return nullptr;

	node *cand = nullptr;

	// Find X in tree
	while(root->val != x){
		if(root->val > x){
			cand = root;
			root = root->left;
		}
		else{
			root = root->right;
		}
	}

	//If cannot find, return nullptr
	if(root == nullptr) return root;

	//The right child of X
	node *right = root->right;

	//If X does not have the right child
	if(!right){
		if(cand) return cand;
		else return nullptr;
	}

	// Find the leftest node from X->right
	node *prev;
	while(right){
		prev = right;
		right = right->left;
	} 

	return prev;
}
```

---

### Xóa node trong BST

#### Mô tả bài toán

Cho root của một BST và giá trị X. Xóa node chứa giá trị X trên BST (giả sử BST chắc chắn có node chứa X).

#### Thuật toán

Đầu tiên chắc chắn là phải tìm node X trên BST.

Khi tìm được, ta sẽ có 3 trường hợp cần quan tâm:

1. Node X là node lá;

2. Node X có một con;

3. Node X có hai con;

Ta sẽ đi tìm node `replacement`, tức là node để thay thế node X sau khi X bị xóa.

Gộp 2 trường hợp `1.` và `2.` lại, ta xét xem node con nào là `nullptr` thì sẽ chọn node con còn lại làm `replacement`. 
Nếu cả hai đều `nullptr` thì `replacement` cũng sẽ là `nullptr` (đây là trường hợp xóa root).

Trường hợp `3.`, ta mặc định `replacement` ban đầu sẽ là con bên phải của X. Sau đó ta tìm node trái nhất từ `replacement`.
Node này sẽ làm `replacement`.

Giả sử `replacement` sau khi dò trái không phải là con phải của X (tức `replacement` có con trái), ta cho `replacement` kế
thừa nhánh phải của X, và cho node cha của `replacement` kế thừa lại con (bên phải) của `replacement`.

Sau đó, ta cho `replacement` kế thừa con bên trái của X.

Trước khi kết thúc, ta kiểm tra xem X có phải là root hay không. Nếu có, ta cho `replacement` làm root mới. Ngược lại, 
ta cho node cha của X nối đến `replacement`.

#### Code

```cpp
node* deleteNode(node *root, int x)
{
	if(!root) return root;

	node *curr = root;
	node *prevCurr = nullptr;
	node *cand = nullptr;
	bool turnedLeft = false;

	while(curr->val != x){
		prevCurr = curr;

		if(curr->val > x) {
			cand = curr;
			curr = curr->left;
			turnedLeft = true;
		}
		else{
			curr = curr->right;
			turnedLeft = false;
		}
	}

	// Bài cho giả định luôn có X, tuy nhiên ta viết thêm dòng này để quen tay nếu đề bài không giả định như vậy
	if(!curr) return root;

	node *rep;
	if(!curr->left || !curr->right){
		rep = curr->left? curr->left : curr->right;
	}
	else{
		node *prevSucc = curr;
		rep = curr->right; // Mặc định replacement là curr->right

		while(rep->left){
			prevSucc = rep;
			rep = rep->left;
		}

		// Nếu replacement không phải là curr->right
	    //1. prevSucc kế thừa con của replacement
	    //2. replacement kế thừa cây phải của curr (curr->right)
		if(rep != curr->right){
			prevSucc->left = rep->right;
			rep->right = curr->right;
		}

		// replacement kế thừa cây trái của curr
		rep->left = curr->left;
	}

	// Root
	if(!prev) root = rep;
	//Not root
	else if(prev->left == curr) prev->left = rep;
	else prev->right = rep;

	delete curr;
	return root;
}
```
