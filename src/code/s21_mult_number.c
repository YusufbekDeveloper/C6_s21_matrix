#include "../s21_matrix.h"

int s21_mult_number(matrix_t* A, double number, matrix_t* result) {
  int error_code = OK;
  if (A == NULL || A->matrix == NULL) {
    error_code = INCORRECT;
  } else {
    if (s21_create_matrix(A->rows, A->columns, result) == 1) {
      error_code = INCORRECT;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * number;
        }
      }
    }
  }
  return error_code;
}