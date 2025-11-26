#include "pch.h"
#include "CppUnitTest.h"
#include "../7.3.cpp"

extern int CountRowsByAvg(int** a, int k, int n, double target_val, int i, int initial_n);
extern void TransformToTriangular(int** a, int k, int n, int pivot_row, int pivot_col);

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab73RecursionTests
{
    TEST_CLASS(Matrix73Tests)
    {
    public:
        int** CreateTestMatrix(int rows, int cols, int static_array[])
        {
            int** Q = new int* [rows];
            for (int i = 0; i < rows; i++) {
                Q[i] = new int[cols];
                for (int j = 0; j < cols; j++) {
                    Q[i][j] = static_array[i * cols + j];
                }
            }
            return Q;
        }

        void DeleteTestMatrix(int** Q, int rows)
        {
            for (int i = 0; i < rows; i++)
                delete[] Q[i];
            delete[] Q;
        }

        TEST_METHOD(Test_CountRowsByAvg)
        {
            const int R = 3, C = 3;
            int data[R * C] = { 10, 1, 1, -5, 2, 3, -2, -2, -2 };
            int** B = CreateTestMatrix(R, C, data);

            const double target_val = 1.0;
            const int expected_count = 2;

            int actual_count = CountRowsByAvg(B, R, C, target_val, 0, C);

            Assert::AreEqual(expected_count, actual_count, L"Test failed for CountRowsByAvg");

            DeleteTestMatrix(B, R);
        }

        TEST_METHOD(Test_TransformToTriangular)
        {
            const int R = 3, C = 3;
            int data[R * C] = { 10, 1, 1, -5, 2, 3, -2, -2, -2 };
            int** B = CreateTestMatrix(R, C, data);

            int expected[R * C] = { 10, 1, 1, 0, 3, 4, 0, 0, 1 };

            TransformToTriangular(B, R, C, 0, 0);

            for (int i = 0; i < R; i++) {
                for (int j = 0; j < C; j++) {
                    int index = i * C + j;
                    wchar_t message[256];
                    swprintf_s(message, L"Mismatch", i, j, expected[index], B[i][j]);

                    Assert::AreEqual(expected[index], B[i][j], message);
                }
            }

            DeleteTestMatrix(B, R);
        }
    };
}