#include"matrix.h"

int main() {
    bool running = true;
    while (running) {
        cout << "\n=== Matrix Menu ===\n";
        cout << "1. Add matrices\n";
        cout << "2. Subtract matrices\n";
        cout << "3. Multiply matrices\n";
        cout << "4. Transpose a matrix\n";
        cout << "5. Inverse a matrix\n";
        cout << "6. Solve system of linear equations\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "Matrix A:\n";
                Matrix A; A.input();
                cout << "Matrix A =\n" << A;
                cout << "Matrix B:\n";
                Matrix B; B.input();
                cout << "Matrix B =\n" << B;
                Matrix C = A + B;
                cout << "A + B =\n" << C;
                break;
            }
            case 2: {
                cout << "Matrix A:\n";
                Matrix A; A.input();
                cout << "Matrix A =\n" << A;
                cout << "Matrix B:\n";
                Matrix B; B.input();
                cout << "Matrix B =\n" << B;
                Matrix C = A - B;
                cout << "A - B =\n" << C;
                break;
            }
            case 3: {
                cout << "Matrix A:\n";
                Matrix A; A.input();
                cout << "Matrix A =\n" << A;
                cout << "Matrix B:\n";
                Matrix B; B.input();
                cout << "Matrix B =\n" << B;
                try {
                    Matrix C = A * B;
                    cout << "A * B =\n" << C;
                } catch (runtime_error& e) {
                    cout << "Error: " << e.what() << "\n";
                }
                break;
            }
            case 4: {
                cout << "Matrix:\n";
                Matrix A; A.input();
                cout << "Matrix A =\n" << A;
                Matrix T = A.transpose();
                cout << "Transpose =\n" << T;
                break;
            }
            case 5: {
                cout << "Matrix:\n";
                Matrix A; A.input();
                cout << "Matrix A =\n" << A;
                try {
                    Matrix invA = A.inverse();
                    cout << "Inverse =\n" << invA;
                } catch (runtime_error& e) {
                    cout << "Cannot invert matrix: " << e.what() << "\n";
                }
                break;
            }
            case 6: {
                cout << "Coefficient matrix A:\n";
                Matrix A; A.input();
                cout << "Matrix A =\n" << A;
                cout << "Right-hand side vector b:\n";
                Matrix b; b.input();
                cout << "Matrix b =\n" << b;
                try {
                    Matrix x = A.solve(b);
                    cout << "Solution:\n";
                    for (int i = 0; i < x.getRows(); i++)
                        cout << "X" << i << " = " << x(i,0) << "\n";
                } catch (runtime_error& e) {
                    cout << "Cannot solve system: " << e.what() << "\n";
                }
                break;
            }
            case 0:
                running = false;
                break;
            default:
                cout << "Invalid option! Try again.\n";
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
