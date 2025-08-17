//
// Created by Willi on 11/08/2025.
//

#include "backup.h"
#include <iostream>
#include <cmath>
#include <string>
#include <vector>

using namespace std ;

double a,b,c,d ;
//I am now going to define the cubic function
double cubic(double x ) {
    return (a* pow(x,3) + b* pow(x,2) + c* pow(x,1) + d* pow(x,0)) ;
}
// Now the first derivative

double numerical_derivative(double (*f)(double), double x, double h = 1e-6 ) {
    return (f(x + h) -f(x - h))/(2*h) ;
}

void list_options (string *response) {
    cout << "Choose the number of your desired function from the list: " << endl;
    cout << "1. Basic Arithmetic\n2. Solving Quadratics\n3. Solving Cubics\n  " <<endl;
    cin >> *response;
}

int main() {
    string response ;
    list_options(&response) ;

    double result ;
    auto current_result = result ;
    vector<double> results ;


    if (response == "1") {
        double num1, num2 ;
        string maths_operator ;
        cout << "Enter the first number: " << endl ;
        cin >> num1 ;

        cout << "Enter your operator (+,-,*,/): " << endl ;
        cin >> maths_operator ;

        cout << "Enter the second number: " << endl ;
        cin >> num2 ;

        if (maths_operator == "+") {
            result = num1 + num2 ;
            cout << "Result = " << result << endl ;
        } else if (maths_operator == "-") {
            result = num1 - num2 ;
            cout << "Result = " << result << endl ;
        } else if (maths_operator == "*") {
            result = num1 * num2;
            cout << "Result = " << result << endl ;
        } else if (maths_operator == "/") {
            if (num2 == 0) {
                cout << "You cannot divide by zero." << endl ;
                return 1; // so that it exits the program
            } else if (num2 != 0) {
                result = num1 / num2;
                cout << "Result = " << result << endl ;
            }
        } else {
            cout << "Error." << endl ;
            return 1 ; // so that it exits the program
        }
        double current_result = result ;
        string continue_calc ;
        cout << "Would you like to continue (Y/N)?" << endl ;
        cin >> continue_calc ;

        while (continue_calc == "Y") { // this while loop is to continue the calculation
            double num_next ; //defining the number that we apply to the current result
            cout << "Enter an operator." << endl ;
            cin >> maths_operator ;
            cout << "Enter the next number: " << endl ;
            cin >> num_next ;

            if (maths_operator == "+") {
                current_result = current_result + num_next ;
                cout << "Result = " << current_result + num_next<< endl ;
                cout << "Do you wish to continue? " << endl ;
                cin >> continue_calc ;
            } else if (maths_operator == "-") {
                current_result = current_result + num_next ;
                cout << "Result = " << current_result << endl ;
                cout << "Do you wish to continue? " ;
                cin >> continue_calc ;
            } else if (maths_operator == "*") {
                current_result = current_result * num_next ;
                cout << "Result = " << current_result << endl ;
                cout << "Do you wish to continue? " ;
                cin >> continue_calc ;
            } else if (maths_operator == "/") {
                if (num_next == 0) {
                    cout << "You cannot divide by zero." << endl ;
                    return 1 ;
                } else if (num_next != 0) {
                    string answer;
                    cout << "Are we dividing the current result by our new number (enter: Y)or the other way around (enter: N)?" << endl ;
                    cin >> answer ;
                    if (answer == "Y") {
                        current_result = current_result / num_next ;
                        cout << "Result = " << current_result << endl ;
                        cout << "Do you wish to continue? " ;
                        cin >> continue_calc ;
                    } else if (answer == "N") {
                        current_result = num_next / current_result ;
                        cout << "Result = " << current_result << endl ;
                        cout << "Do you wish to continue? " ;
                        cin >> continue_calc ;
                    }
                    }
                else { cout << "Error." << endl ;
                    return 1 ;
                }
            }
            }
        if (continue_calc == "N") {}
        cout << "Goodbye." << endl ;
        }



    if (response == "2") {
        cout << "Enter your quadratic in the form ax^2 + bx + c = 0:" << endl ;
        cout << "a = " ;
        cin >> a ;
        cout << "b = " ;
        cin >> b ;
        cout << "c = " ;
        cin >> c ;
        double discriminant = pow(b,2) - 4 * a * c ;
        if (discriminant >= 0) {
            cout << "x = " << (- b + sqrt (pow(b,2) - 4*a*c))/(2*a) <<endl ;
            cout << "x = " << (- b - sqrt (pow(b,2) - 4*a*c))/(2*a) <<endl ;
        } else if (discriminant < 0) {
            cout << "No real roots." << endl ;
        }
     }
    vector<double> roots ;
    string another_root="Y" ;

    if (response == "3") {
        cout << "Enter your polynomial in the form ax^3 + bx^2 + cx + d = 0:" << endl ;
        cout << "a = " ;
        cin >> a ;
        cout << "b = " ;
        cin >> b ;
        cout << "c = " ;
        cin >> c ;
        cout << "d = " ;
        cin >> d ;
        while (another_root == "Y") {
            /* we are going to use Newton-Raphson so we need to define an initial guess x_0 and a change, h, */
            cout << "What is your initial guess? " << endl ;
            double x ;
            cin >> x ;
            const double h = 1e-6 ;
            const double tolerance = 1e-6 ;
            cout << "What is the maximum number of iterations you want to use?" << endl ;
            int max_iter ;
            cin >> max_iter ;

            bool root_found = false ; /* here we enter boolean to keep track of whether
                                        we have found any roots*/
            // Now Newton-Raphson method
            for (int i = 0 ; i < max_iter ; i++) { // this for loop allows to iterate up to 100 times
                double fx = cubic(x) ; /* this calls the function cubic(x) (see line 161) and inputs our
                                          initial guess stored in the variable x */
                double fpx = numerical_derivative(cubic, x, h) ; /* fp meaning f prime, fpx thus the prime
                                                                    of f at x. fpx is thus the slope */
                /*remember in Newton-Raphson: x_n+1 =x_n -f(x)/f'(x) ===> as f'(x) this becomes unstable
                 *so we want to stop the iteration as f'(x) approaches 0. Equally we want to get them to try another guess*/

                if (fabs(fpx) < 1e-12) { /* we cannot divide by 0 (i.e. the turning point of the function) and hence as fpx approaches 0
                                            we take it to be 0 and thus there is no root from that guess*/
                    cout << "Derivative too small. Stopping iteration." << endl ;
                    break ; /* if we hadn't used a break the for loop would become somewhat unstable*/

                }
                double x_next = x - fx / fpx ;
                if (fabs(x_next - x) < tolerance) { /*this is what we are calling a convergence check- it is seeing
                                                whether the next iteration is significantly different from the prior */
                    cout << "Root found: x = " << x_next << endl ;
                    roots.push_back (x_next) ;
                    root_found = true ;
                    break; //here we use a break for a different reason, this is when solution has converged to the root//
 // the breaks in the for loop immediately exit the loop- this is useful when the derivative gets too small or the solution converges to the root//
                    //it therefore saves us from doing all max_iter unnecessarily//
                }
                x = x_next ; //when we find a solution within the tolerance we can define the root as the solution
            }
        if (!root_found) { //we need to acknowledge cases where we do not find a root
            cout << "No root found with this guess." << endl ;
        }
            cout << "Would you like to try another guess? (Y/N)";
            cin >> another_root ;

        }
    cout << "All roots found: " << endl ; // this allows me to print the roots stored in the vector.
        for (double r : roots) {
            cout << r << endl ;
        }
    }
    return 0 ;
}
