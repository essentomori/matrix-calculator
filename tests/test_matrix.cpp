#include <gtest/gtest.h> 
#include "matrix.h" 
TEST(MatrixTest, CreateAndFree) { 
Matrix m = create_matrix(2, 2); 
EXPECT_EQ(m.rows, 2); 
EXPECT_EQ(m.cols, 2); 
EXPECT_NE(m.data, nullptr); 
free_matrix(m); 
} 
TEST(MatrixTest, InvalidSize) { 
EXPECT_THROW(create_matrix(-1, 2), std::invalid_argument); 
} 
TEST(MatrixTest, MatrixAddition) { 
Matrix A = create_matrix(2, 2); 
Matrix B = create_matrix(2, 2); 
A.data[0][0] = 1; A.data[0][1] = 2; 
A.data[1][0] = 3; A.data[1][1] = 4; 
B.data[0][0] = 5; B.data[0][1] = 6; 
B.data[1][0] = 7; B.data[1][1] = 8; 
Matrix C = matrix_add(A, B); 
EXPECT_EQ(C.data[0][0], 6); 
EXPECT_EQ(C.data[0][1], 8); 
EXPECT_EQ(C.data[1][0], 10); 
EXPECT_EQ(C.data[1][1], 12); 
free_matrix(A); 
free_matrix(B); 
free_matrix(C); 
} 
TEST(MatrixTest, MatrixMultiplication) { 
Matrix A = create_matrix(2, 2); 
Matrix B = create_matrix(2, 2); 
A.data[0][0] = 1; A.data[0][1] = 2; 
A.data[1][0] = 3; A.data[1][1] = 4; 
B.data[0][0] = 5; B.data[0][1] = 6; 
B.data[1][0] = 7; B.data[1][1] = 8; 
Matrix C = matrix_multiply(A, B); 
EXPECT_EQ(C.data[0][0], 19); 
EXPECT_EQ(C.data[0][1], 22); 
EXPECT_EQ(C.data[1][0], 43); 
EXPECT_EQ(C.data[1][1], 50); 
free_matrix(A); 
free_matrix(B); 
free_matrix(C); 
}

// ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ: тесты транспонирования
TEST(MatrixTest, TransposeRegular) {
    // исходная 2×3 матрица
    Matrix A = create_matrix(2, 3);
    double vals[6] = {1, 2, 3, 4, 5, 6};
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++)
            A.data[i][j] = vals[i * 3 + j];

    Matrix At = matrix_transpose(A);
    // ожидаемая 3×2 матрица
    EXPECT_DOUBLE_EQ(At.data[0][0], 1);
    EXPECT_DOUBLE_EQ(At.data[0][1], 4);
    EXPECT_DOUBLE_EQ(At.data[1][0], 2);
    EXPECT_DOUBLE_EQ(At.data[1][1], 5);
    EXPECT_DOUBLE_EQ(At.data[2][0], 3);
    EXPECT_DOUBLE_EQ(At.data[2][1], 6);

    free_matrix(A);
    free_matrix(At);
}

TEST(MatrixTest, TransposeSingleElement) {
    Matrix A = create_matrix(1, 1);
    A.data[0][0] = 7.5;
    Matrix At = matrix_transpose(A);
    EXPECT_DOUBLE_EQ(At.data[0][0], 7.5);
    free_matrix(A);
    free_matrix(At);
}

TEST(MatrixTest, TransposeSquare) {
    Matrix A = create_matrix(2, 2);
    A.data[0][0] = 1; A.data[0][1] = 2;
    A.data[1][0] = 3; A.data[1][1] = 4;
    Matrix At = matrix_transpose(A);
    EXPECT_DOUBLE_EQ(At.data[0][1], 3); // проверяем симметричность
    EXPECT_DOUBLE_EQ(At.data[1][0], 2);
    free_matrix(A);
    free_matrix(At);
}
