#include<iostream>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include <cmath>
using namespace std;

class Matrix{
    friend ostream& operator<<(ostream& out, const Matrix& mat);
    vector<vector<double>> data;
    int rows;
    int cols;

    public:
        Matrix() { set_dimension(); }

        Matrix(int m, int n) : rows(m), cols(n) {
            data.resize(rows);
            for (int i = 0; i < rows; i++) data[i].resize(cols);
        }

        int getRows() const { return rows; }
        int getCols() const { return cols; }

        void set_dimension(){
            cout << "How many rows?\n>";
            cin >> rows;
            cout << "How many columns?\n>";
            cin >> cols;

            data.resize(rows);
            for (int i = 0; i < rows; i++)
                data[i].resize(cols);
        }

        void dimension_preview() const {
            cout << "Matrix preview (" << rows << "x" << cols << "):\n";

            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    cout << "[ ] ";
                }
                cout << "\n";
            }
        }

        void input(){
            dimension_preview();
            cout << "Enter matrix elements:\n";
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    cout << "a[" << i << "][" << j << "] = ";
                    double x;
                    cin >> x;
                    data[i][j] = x;
                }
            }
        }
        double& operator()(int i, int j) {
             return data[i][j];
        }

        double  operator()(int i, int j) const {
             return data[i][j];
            }

        Matrix operator+(Matrix& other) const {
            if (rows != other.rows || cols != other.cols)
                throw runtime_error("Matrix dimensions do not match!");

            Matrix result(rows, cols);
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    result(i,j) = data[i][j] + other(i,j);

            return result;
        }

        Matrix operator-(Matrix& other) const {
            if (rows != other.rows || cols != other.cols)
                throw runtime_error("Matrix dimensions do not match!");

            Matrix result(rows, cols);
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    result(i,j) = data[i][j] - other(i,j);

            return result;
        }

        Matrix operator*(const Matrix& other) const {
            if (cols != other.rows)
                throw runtime_error("Matrix dimensions do not allow multiplication!");

            Matrix result(rows, other.cols);
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < other.cols; j++) {
                    result(i,j) = 0;
                    for (int k = 0; k < cols; k++) {
                        result(i,j) += data[i][k] * other(k,j);
                    }
                }
            }
            return result;
        }

        Matrix operator*(double& x) const{
            Matrix result(rows, cols);
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    result(i, j) = data[i][j] * x;
                }
            }
            return result;
        }



        Matrix transpose() const {
            Matrix t(cols, rows);  
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    t.data[j][i] = data[i][j]; 
                }
            }
            return t;
        }

        Matrix inverse() const {
            if (rows != cols) {
                throw runtime_error("Matrix must be square to invert.");
            }

            int n = rows;
            Matrix aug(n, 2*n);

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    aug(i,j) = data[i][j];
                }
                for (int j = 0; j < n; j++) {
                    aug(i,n+j) = (i==j?1.0:0.0);
                }
            }

            const double EPS = 1e-12;

        
            for (int i = 0; i < n; i++) {
            
                int pivot_row = i;
                for (int r = i+1; r < n; r++) {
                    if (fabs(aug(r,i)) > fabs(aug(pivot_row,i))) {
                        pivot_row = r;
                    }
                }

                if (fabs(aug(pivot_row,i)) < EPS) {
                    throw runtime_error("Matrix is singular (no inverse).");
                }

                if (pivot_row != i) {
                    for (int c = 0; c < 2*n; c++) {
                        swap(aug(i,c), aug(pivot_row,c));
                    }
                }

                double pivot = aug(i,i);
                for (int c = 0; c < 2*n; c++) {
                    aug(i,c) /= pivot;
                }

                for (int r = 0; r < n; r++) {
                    if (r == i) continue;
                    double factor = aug(r,i);
                    for (int c = 0; c < 2*n; c++) {
                        aug(r,c) -= factor * aug(i,c);
                    }
                }
            }

            Matrix inv(n,n);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    inv(i,j) = aug(i,n+j);
                }
            }
            return inv;
        }

        Matrix solve(const Matrix& b) const {
            if (rows != cols) {
                throw runtime_error("Coefficient matrix must be square to solve system!");
            }
            if (b.rows != rows || b.cols != 1) {
                throw runtime_error("Right-hand side vector must have same number of rows as coefficient matrix and be a column vector!");
            }
            return this->inverse() * b;
        }
};

ostream& operator<<(ostream& out, const Matrix& mat){
    for(const auto& row : mat.data){
        for(const double& val : row){
            out << val << " ";
        }
        out << "\n";
    }
    return out;
}
