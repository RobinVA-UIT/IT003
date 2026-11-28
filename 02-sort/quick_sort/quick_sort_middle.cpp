#include <iostream>
#include <vector>

using namespace std;

void print_arr(vector<int>& arr) {
    cout << '\n';
    for (auto& x : arr) cout << x << " ";
}

void quicksort(vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int pivot = arr[left + (right - left) / 2];
    int i = left, j = right;
    cout << "\n" << left << " " << right << " pivot = " << pivot << '\n';

    while (i <= j) {
        while (arr[i] <= pivot) ++i;
        while (arr[j] >= pivot) --j;

        if (i <= j) {
            swap(arr[i], arr[j]);
            ++i;
            --j;
        }

        print_arr(arr);
    }

    if (left < j) quicksort(arr, left, j);
    if (i < right) quicksort(arr, i, right);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> arr(n);

    for (auto& x : arr) cin >> x;

    quicksort(arr, 0, n - 1);

    return 0;
}
