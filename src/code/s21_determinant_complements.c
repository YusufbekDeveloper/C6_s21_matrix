#include <math.h>

#include "../s21_matrix.h"

void calc_minor(matrix_t *A, matrix_t *minor, int skip_row, int skip_col,
                int size) {
  int x = 0;
  for (int i = 0; i < size; i++) {
    int y = 0;
    for (int j = 0; j < size; j++) {
      if (i != skip_row && j != skip_col) {
        minor->matrix[x][y] = A->matrix[i][j];
        y++;
      }
    }
    if (y == size - 1) {
      x++;
      y = 0;
    }
  }
}

double calc_determinant(matrix_t *A, int size) {
  if (size == 1) return A->matrix[0][0];
  double result = 0;
  int sign = 1;
  matrix_t minor;
  s21_create_matrix(size - 1, size - 1, &minor);
  for (int i = 0; i < size; i++) {
    calc_minor(A, &minor, 0, i, size);
    result += sign * A->matrix[0][i] * calc_determinant(&minor, size - 1);
    sign = -sign;
  }
  s21_remove_matrix(&minor);
  return result;
}

int s21_determinant(matrix_t *A, double *result) {
  // eliminate to get diagonal matrix, then just multiply diagonal elements to
  // get determinanat
  int error_code = OK;
  if (A == NULL || A->matrix == NULL) {
    error_code = INCORRECT;
  } else if (A->columns != A->rows) {
    error_code = CALC_ERROR;
  } else {
    *result = calc_determinant(A, A->rows);
  }
  return error_code;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int error_code = OK;
  if (A == NULL || A->matrix == NULL) {
    error_code = INCORRECT;
  } else if (A->columns <= 0 || A->columns != A->rows) {
    error_code = CALC_ERROR;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    if (A->rows == 1) {
      result->matrix[0][0] = 1;
    } else {
      matrix_t minor;
      s21_create_matrix(A->rows - 1, A->columns - 1, &minor);
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          calc_minor(A, &minor, i, j, A->rows);
          int sign = (i + j) % 2 == 0 ? 1 : -1;
          result->matrix[i][j] = sign * calc_determinant(&minor, A->rows - 1);
        }
      }
      s21_remove_matrix(&minor);
    }
  }
  return error_code;
}
