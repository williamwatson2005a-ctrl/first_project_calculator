#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std ;

void list_options (string *response) {
    cout << "Choose the number of your desired function from the list: " << endl;
    cout << "1. Basic Arithmetic\n2. Solving Quadratics\n3. Solving Cubics\n  " <<endl;
    cin >> *response;
}
void prepare_arithmetic (string &maths_operator, double &number1, double &number2) {
    cout << "Enter first number: \n";
    cin >> number1;
    cout << "Enter operator (+,-,*,/): \n";
    cin >> maths_operator ;
    cout << "Enter second number: \n";
    cin >> number2 ;
}

void prepare_subsequent (string &maths_operator, double &number_next) {
    cout << "Enter an operator (+,-,*,/): " << endl ;
    cin >> maths_operator ;
    cout << "Enter another number: " << endl ;
    cin >> number_next ;
}

void continuation (string &continue_response) {
    cout << "Would you like to continue with this sum (A), do a different one (B), or exit (C)?" << endl ;
    cin >> continue_response ;
}

double summation (double number1, double number2) {
    return number1 + number2;
}

double subtraction (double number1, double number2) {
    return number1 - number2;
}
double multiplication (double number1, double number2) {
    return number1 * number2;
}
double division (double number1, double number2) {
    cout << "Are we dividing the first number by the second? (Y/N)" << endl;
    string division_answer;
    cin >> division_answer;
    if (division_answer == "Y") {
        return number1 / number2;
    }
    else {
            return number2 / number1;
    }
}

void quadratic (double &a, double &b, double &c) {
    cout << "Enter your quadratic equation in the form: ax^2 + bx + c = 0 " << endl ;
    cout << "a = " << endl ;
    cin >> a ;
    cout << "b = " << endl ;
    cin >> b ;
    cout << "c = " << endl ;
    cin >> c ;
    if (pow(b,2) - 4*a*c >= 0) {
        double first_root = (-b + sqrt(pow(b,2)-4*a*c))/(2*a) ;
        cout << "x = " << first_root << endl ;
        double second_root = (-b - sqrt(pow(b,2) - 4*a*c))/(2*a) ;
        if (second_root != first_root ) {
            cout << "x = " << second_root << endl ;
        }
        else {
            cout << "Repeated root" << endl ;
        }
    }

}

void cubic_preparation(double &a, double &b, double &c, double &d) {
    cout << "Enter your cubic in the form: ax^3 + bx^2 + cx + d = 0" << endl ;
    cout << "a = " ;
    cin >> a ;
    cout << "b = " ;
    cin >> b ;
    cout << "c = " ;
    cin >> c ;
    cout << "d = " ;
    cin >> d ;

    }

double a, b, c, d ;
double cubic (double x) {
    return a*pow(x,3) + b*pow(x,2) + c*pow(x,1) + d*pow(x,0);
}

double numerical_derivative(double (*f)(double), double x, double h = 1e-6 ) {
    return (f(x + h) - f(x - h)) / (2*h) ;
}

void iterating_cubic_function (int max_iterations) {
    vector <double> roots ;
    cout << "Enter the maximum number of times you want to iterate: " << endl ;
    cin >> max_iterations ;
    string finding_roots = "Y" ;
    while (finding_roots == "Y" ) {
        bool root_found = false ;
        cout << "Make an initial guess for the root of f(x): " << endl ;
    double x ;
    cin >> x ;
        for (int i=0; i < max_iterations; i++) {
            const double tolerance = 1e-4;
            const double h = 1e-6;
            double fx = cubic(x) ;
            double fpx = numerical_derivative(cubic, x, h) ;
            if (abs(fpx) < tolerance) {
                cout << "Derivative is close to 0. Stopping iteration. " << endl ;
                break ;
            }
            double x_next = x - fx / fpx ;
                if (abs(x_next - x ) < tolerance) {
                    cout << "Root found! \t" << "x = " << x_next << endl ;
                    roots.push_back(x_next);
                    root_found = true ;
                    break ;
                }
            x = x_next ;
        }
        if (!root_found){
            cout << "No root found with x = " << x << endl ;
        }
        cout << "Would you like to have another guess? (Y/N)" << endl ;
        cin >> finding_roots ;
    }
cout << "The roots you have found are: " << endl ;
    for (double r : roots) {
        cout << r  << ",\t"  ;
    }
    cout << "\n" ;
}

int main () {
    string ultimatum = "D" ;
    while (ultimatum == "D") {
        string response;
        list_options (&response);

        if (response == "1") {
            vector <double> results;
            double num1, num2;
            string maths_operator ;
            string continue_response = "B";

            while (continue_response != "C") {

                if (continue_response != "B") {

                    if (continue_response == "A") {
                        double num_next;
                        double last_result = results.back();
                        prepare_subsequent(maths_operator, num_next);

                        double result;
                        if (maths_operator == "+") {
                            result = summation(last_result, num_next);
                        } else if (maths_operator == "-") {
                            result = subtraction(last_result, num_next);
                        } else if (maths_operator == "*") {
                            result = multiplication(last_result, num_next);
                        } else if (maths_operator == "/") {
                            result = division(last_result, num_next);
                        } else {
                            cout << "Invalid operator. " << endl;
                        }
                        cout << result << endl;
                        results.push_back(result);
                        continuation(continue_response);

                    } else {
                        cout << "Invalid choice, choose again: " << endl;
                        cin >> continue_response;
                    }

                } else {
                    prepare_arithmetic(maths_operator, num1, num2);

                    double result;
                    if (maths_operator == "+") {
                        result = summation(num1, num2);
                    } else if (maths_operator == "-") {
                        result = subtraction(num1, num2);
                    } else if (maths_operator == "*") {
                        result = multiplication(num1, num2);
                    } else if (maths_operator == "/") {
                        result = division(num1, num2);
                    } else {
                        cout << "Invalid operator. " << endl;
                    }
                    cout << result << endl;
                    results.push_back(result);
                    continuation(continue_response);
                }
            }
            cout << "Here are your results: " ;
            for (double r : results) {
                cout << r  << "\t" << endl ;
            }

        }

        if (response == "2") {
            double a, b, c ;
            quadratic (a, b, c) ;
        }

        if (response == "3") {
            int max_iter ;
            cubic_preparation(a, b, c, d) ;
            iterating_cubic_function (max_iter) ;
        }
        cout << "Change function: (Press D if Yes, Press E to leave)" << endl ;
        cin >> ultimatum ;
    }
        cout << "Goodbye." << endl;


    return 0;
}




