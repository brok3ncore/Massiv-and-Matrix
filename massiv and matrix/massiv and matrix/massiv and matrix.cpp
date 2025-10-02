#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

vector<int> generateArray(int size, int minVal, int maxVal) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = minVal + rand() % (maxVal - minVal + 1);
    }
    return arr;
}

void printArray(const vector<int>& arr, const string& msg) {
    cout << msg;
    cout << "{ ";
    for (int val : arr) cout << val << " ";
    cout << "}" << endl;
}

vector<int> intersection(const vector<int>& a, const vector<int>& b) {
    set<int> sa(a.begin(), a.end()), sb(b.begin(), b.end()), res;
    for (int x : sa) if (sb.count(x)) res.insert(x);
    return vector<int>(res.begin(), res.end());
}

vector<int> symmetricDifference(const vector<int>& a, const vector<int>& b) {
    set<int> sa(a.begin(), a.end()), sb(b.begin(), b.end()), res;
    for (int x : sa) if (!sb.count(x)) res.insert(x);
    for (int x : sb) if (!sa.count(x)) res.insert(x);
    return vector<int>(res.begin(), res.end());
}

vector<int> unionSet(const vector<int>& a, const vector<int>& b) {
    set<int> sa(a.begin(), a.end());
    sa.insert(b.begin(), b.end());
    return vector<int>(sa.begin(), sa.end());
}

void taskArrays() {
    vector<int> A = generateArray(20, 10, 99);
    vector<int> B = generateArray(20, 10, 99);

    printArray(A, "Массив A: ");
    printArray(B, "Массив B: ");

    auto inter = intersection(A, B);
    auto diff = symmetricDifference(A, B);
    auto uni = unionSet(A, B);

    printArray(inter, "Пересечение: ");
    printArray(diff, "Только в одном массиве: ");
    printArray(uni, "Объединение: ");
}

vector<vector<int>> generateMatrix(int M, int N, int minVal, int maxVal) {
    vector<vector<int>> mat(M, vector<int>(N));
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            mat[i][j] = minVal + rand() % (maxVal - minVal + 1);
        }
    }
    return mat;
}

void printMatrix(const vector<vector<int>>& mat, const string& msg) {
    cout << msg << endl;
    for (const auto& row : mat) {
        for (int val : row) {
            cout.width(4);
            cout << val;
        }
        cout << endl;
    }
    cout << endl;
}

vector<vector<int>> sortRows(const vector<vector<int>>& mat) {
    vector<vector<int>> res = mat;
    for (auto& row : res) {
        sort(row.begin(), row.end());
    }
    return res;
}

vector<vector<int>> sortCols(const vector<vector<int>>& mat) {
    int M = mat.size(), N = mat[0].size();
    vector<vector<int>> res = mat;
    for (int j = 0; j < N; j++) {
        vector<int> col(M);
        for (int i = 0; i < M; i++) col[i] = res[i][j];
        sort(col.begin(), col.end());
        for (int i = 0; i < M; i++) res[i][j] = col[i];
    }
    return res;
}

vector<vector<int>> sortWholeMatrix(const vector<vector<int>>& mat) {
    int M = mat.size(), N = mat[0].size();
    vector<int> flat;
    for (auto& row : mat) flat.insert(flat.end(), row.begin(), row.end());
    sort(flat.begin(), flat.end());

    vector<vector<int>> res(M, vector<int>(N));
    int idx = 0;
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            res[i][j] = flat[idx++];
        }
    }
    return res;
}

void taskMatrix() {
    int M, N;
    cout << "Введите размеры матрицы (M N): ";
    cin >> M >> N;

    auto mat = generateMatrix(M, N, 1, 100);
    printMatrix(mat, "Исходная матрица:");

    auto rowSorted = sortRows(mat);
    printMatrix(rowSorted, "Сортировка по строкам:");

    auto colSorted = sortCols(mat);
    printMatrix(colSorted, "Сортировка по столбцам:");

    auto wholeSorted = sortWholeMatrix(mat);
    printMatrix(wholeSorted, "Сортировка всей матрицы:");
}


int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));
    int choice;

    cout << "Выберите задачу:" << endl;
    cout << "1 - Объединение, пересечение, разность массивов" << endl;
    cout << "2 - Сортировка матрицы" << endl;
    cout << "Ваш выбор: ";
    cin >> choice;

    if (choice == 1) {
        taskArrays();
    }
    else if (choice == 2) {
        taskMatrix();
    }
    else {
        cout << "Некорректный выбор!" << endl;
    }

    return 0;
}
