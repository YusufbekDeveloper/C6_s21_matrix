#include "../s21_matrix.h"

int s21_transpose(matrix_t* A, matrix_t* result) {
  int error_code = OK;
  if (A == NULL || A->matrix == NULL) {
    error_code = INCORRECT;
  } else {
    if (s21_create_matrix(A->columns, A->rows, result) == INCORRECT) {
      error_code = INCORRECT;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[j][i] = A->matrix[i][j];
        }
      }
    }
  }
  return error_code;
}