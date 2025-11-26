#include <iostream>
#include <iomanip>
#include <time.h> 
#include <cmath> 

using namespace std;

void CreateRow(int** a, const int rowNo, const int colCount,
    const int Low, const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < colCount - 1)
        CreateRow(a, rowNo, colCount, Low, High, colNo + 1);
}

void CreateRows(int** a, const int rowCount, const int colCount,
    const int Low, const int High, int rowNo)
{
    if (rowNo >= rowCount) return;
    CreateRow(a, rowNo, colCount, Low, High, 0);
    CreateRows(a, rowCount, colCount, Low, High, rowNo + 1);
}

void PrintRow(int** a, const int rowNo, const int colCount, int colNo)
{
    cout << setw(8) << a[rowNo][colNo];
    if (colNo < colCount - 1)
        PrintRow(a, rowNo, colCount, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, const int rowCount, const int colCount, int rowNo)
{
    if (rowNo >= rowCount) {
        cout << endl;
        return;
    }
    PrintRow(a, rowNo, colCount, 0);
    PrintRows(a, rowCount, colCount, rowNo + 1);
}

void SwapRowElements(int** a, int r1, int r2, int n, int j)
{
    if (j >= n) return;
    int tmp = a[r1][j];
    a[r1][j] = a[r2][j];
    a[r2][j] = tmp;
    SwapRowElements(a, r1, r2, n, j + 1);
}

void SwapRows(int** a, int r1, int r2, int n)
{
    SwapRowElements(a, r1, r2, n, 0);
}



void EliminateRow(int** a, int pivot_row, int target_row, int n, int j, double multiplier)
{
    if (j >= n) return;
    a[target_row][j] = (int)round((double)a[target_row][j] - (double)a[pivot_row][j] * multiplier);

    EliminateRow(a, pivot_row, target_row, n, j + 1, multiplier);
}

void EliminateBelowOPORNIY_EL(int** a, int k, int n, int pivot_row, int current_row, int pivot_col)
{
    if (current_row >= k) return;

    if (a[pivot_row][pivot_col] != 0 && a[current_row][pivot_col] != 0)
    {
        double multiplier = (double)a[current_row][pivot_col] / a[pivot_row][pivot_col];
        EliminateRow(a, pivot_row, current_row, n, pivot_col, multiplier);
    }

    EliminateBelowOPORNIY_EL(a, k, n, pivot_row, current_row + 1, pivot_col);
}

int Find_OPORNIY_EL_Row(int** a, int k, int pivot_col, int start_row)
{
    if (start_row >= k) return -1;
    if (a[start_row][pivot_col] != 0) return start_row;
    return Find_OPORNIY_EL_Row(a, k, pivot_col, start_row + 1);
}

void TransformToTriangular(int** a, int k, int n, int pivot_row, int pivot_col)
{
    if (pivot_row >= k || pivot_col >= n) return;

    if (a[pivot_row][pivot_col] == 0)
    {
        int swap_row = Find_OPORNIY_EL_Row(a, k, pivot_col, pivot_row + 1);

        if (swap_row != -1)
        {
            SwapRows(a, pivot_row, swap_row, n);
        }
        else
        {
            TransformToTriangular(a, k, n, pivot_row, pivot_col + 1);
            return;
        }
    }

    EliminateBelowOPORNIY_EL(a, k, n, pivot_row, pivot_row + 1, pivot_col);

    TransformToTriangular(a, k, n, pivot_row + 1, pivot_col + 1);
}


long long CalculateRowSum(int** a, int row, int n, int j)
{
    if (j >= n) return 0;
    return (long long)a[row][j] + CalculateRowSum(a, row, n, j + 1);
}

int CountRowsByAvg(int** a, int k, int n, double target_val, int i, int initial_n)
{
    if (i >= k) return 0;

    long long sum = CalculateRowSum(a, i, n, 0);
    double avg = (double)sum / initial_n;

    int current_count = (avg < target_val) ? 1 : 0;

    return current_count + CountRowsByAvg(a, k, n, target_val, i + 1, initial_n);
}

int main()
{
    srand(time(NULL));
    int Low = -10;
    int High = 10;

    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    CreateRows(a, rowCount, colCount, Low, High, 0);

    double target_val_for_avg = 1.0;
    cout << "\nbel. average: " << target_val_for_avg << endl;

    cout << "\nSTART:\n";
    PrintRows(a, rowCount, colCount, 0);

    int row_count_by_avg = CountRowsByAvg(a, rowCount, colCount, target_val_for_avg, 0, colCount);
    cout << "avg < " << target_val_for_avg << ": " << row_count_by_avg << endl;

    TransformToTriangular(a, rowCount, colCount, 0, 0);

    cout << "Final:\n";
    PrintRows(a, rowCount, colCount, 0);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;
    return 0;
}