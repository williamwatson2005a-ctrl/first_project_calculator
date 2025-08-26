#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std ;

void list_options (string *response) { //we use a pointer to "hold the address of another variable": so if we need a variable to hold different variables then this is appropriate.
    cout << "Choose the number of your desired function from the list: " << endl; //setting up to take user input to choose calculator function
    cout << "1. Basic Arithmetic\n2. Solving Quadratics\n3. Solving Cubics\n  " <<endl; //illustrating options
    cin >> *response; //getting user input and storing it in the pointer response. When the program loops back around, because it is a pointer they are able to choose the function again.
}
void prepare_arithmetic (string &maths_operator, double &number1, double &number2) { //a prepare_arithmetic function to get user input so that we can execute it later.
    cout << "Enter first number: \n";
    cin >> number1; //getting user input for each number
    cout << "Enter operator (+,-,*,/): \n"; //this determines which return statement gets called on in main.
    cin >> maths_operator ;
    cout << "Enter second number: \n";
    cin >> number2 ;
}

void prepare_subsequent (string &maths_operator, double &num_next) { // we are passing the alias variables through maths_operator and num_next (called them the same thing in main for convenience)
    cout << "Enter an operator (+,-,*,/): " << endl ; //preparing to get input for the users operator
    cin >> maths_operator ; //getting the input
    cout << "Enter another number: " << endl ; //preparing to get another number from the user to apply to the last result
    cin >> num_next ; //getting the next number
}

void continuation (string &continue_response) { //the continuation function is used to see whether they want to carry on with their arithmetic
    cout << "Would you like to continue with this sum (A), do a different one (B), or exit (C)?" << endl ;
    cin >> continue_response ; //the response will then determine whether we are in our while loop or not (i.e. if they choose C). If not C then the options A and B determine which 'if' statement to access
}

double summation (double number1, double number2) { //we make a function to return the sum of the two numbers we input.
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

void quadratic (double &a, double &b, double &c) { //importantly passing by reference
    string try_again = "Y" ; //we declare a variable called try_again. This is used when the discriminant is less than 0 and hence there are no real roots - we want them to have the opportunity to try a different quadratic equation.
    while (try_again == "Y") { //while the try_again variable is equal to Y (Yes), then we get user input and solve the quadratic equation.
        cout << "Enter your quadratic equation in the form: ax^2 + bx + c = 0 " << endl ;
        cout << "a = " << endl ;
        cin >> a ;
        cout << "b = " << endl ;
        cin >> b ;
        cout << "c = " << endl ;
        cin >> c ;
        if (pow(b,2) - 4*a*c >= 0) { //testing for the discriminant to see whether we can get results for the quadratic with real numbers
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
        else {
            cout << "No real roots." << endl ;
            cout << "Would you like to try again? (Y/N)" << endl ;
            cin >> try_again ;
        }
    } //outside the while loop we don't really to put anything - if they don't want to try again they get the choice to exit the program anyway.
}

void cubic_preparation(double &a, double &b, double &c, double &d) { //here we are getting input from the user.
    cout << "Enter your cubic in the form: ax^3 + bx^2 + cx + d = 0" << endl ;
    cout << "a = " ; //we want the users input to be passed through the function, hence we pass by reference
    cin >> a ; //if we passed by value then it would simply take a copy of what is already stored in these values (a,b,c,d) which are not the same as the ones in main.
    cout << "b = " ;
    cin >> b ;
    cout << "c = " ;
    cin >> c ;
    cout << "d = " ;
    cin >> d ;

    }

double a, b, c, d ;
double cubic (double x) { //here we are defining the cubic function and having it return the correct strucutre.
    return a*pow(x,3) + b*pow(x,2) + c*pow(x,1) + d*pow(x,0);
}

double numerical_derivative(double (*f)(double), double x, double h = 1e-6 ) { //we do it this way because we are not wanting an equation for the derivative, rather a value. Hence we want the associated y values at f(x) and f(x+h)
    return (f(x + h) - f(x - h)) / (2*h) ; //we use this form of the derivative because it has a smaller error.
}

void iterating_cubic_function (int max_iterations) {
    vector <double> roots ; //declaring a vector to store our roots in as doubles
    cout << "Enter the maximum number of times you want to iterate: " << endl ; //we want a maximum times that the function will iterate so it does not run forever if divergent.
    cin >> max_iterations ; //storing user input
    string finding_roots = "Y" ; //declaring and initializing the variable finding_roots. When this is set to yes we will access our while loop.
    while (finding_roots == "Y" ) {
        bool root_found = false ; //we introduce a boolean and set it to false
        cout << "Make an initial guess for the root of f(x): " << endl ; //we need an initial starting x value on our function
    double x ;
    cin >> x ; //storing the initial value and calling it x
        for (int i=0; i < max_iterations; i++) { //we need to then complete the iteration. We use a for loop: "for a value i, that starts at 0, and is less than the maximum number of iterations, complete the following code, then on the next loop at 1 onto the value of i"
            const double tolerance = 1e-4; //we define a constant value for the tolerance of our iteration- this is so when the difference between the next value from the iteration and the one prior is less we just call it the prior (it is close enough).
            const double h = 1e-6; //we make a constant value for h, i.e. the width of the triangle from which we get the derivative from.
            double fx = cubic(x) ; //we define the function, fx, and set it equal to the cubic function. We pass the value x through the cubic.
            double fpx = numerical_derivative(cubic, x, h) ; //now we define the first derivative, fpx, and set it equal to the numerical derivative by passing through the cubic function, the x value, and the h value.
            if (abs(fpx) < tolerance) { //within the for loop we want to test whether the slope is approaching 0- if it is then we will unlikely ever get a root and hence we want the iteration to stop.
                cout << "Derivative is close to 0. Stopping iteration. " << endl ;
                break ; //this helps us exit the current loop that we are in.
            }
            double x_next = x - fx / fpx ; //still within the for loop we define the value of x_next as per the Newton-Raphson method.
                if (abs(x_next - x ) < tolerance) { //this now tests whether the absolute value between x and x_next is different to some level of tolerance.
                    cout << "Root found! \t" << "x = " << x_next << endl ; // if the difference is less than tolerance then the value of the root is x_next to some level of accuracy.
                    roots.push_back(x_next); //we store this in the vector roots.
                    root_found = true ; //we have now found a root so we update our boolean.
                    break ;
                }
            x = x_next ; // we must also consider that we want the value of x to be stored in x_next. This is so when we go round the for loop again we aren't testing the original x value, rather we are testing the case where x_next is equal to x and the value of what effectively x_next2 will equal and whether that is different from x_next1.
        } //we now exit the for loop - we have stored the value of x_next in x, so when we increment i by 1 and i<max_iterations, it does the loop but with x_next in for x.
        if (!root_found){ //if we don't find a root (i.e. root_found != true) then we want to tell the user that the for loop's iteration didn't converge for that x value.
            cout << "No root found with x = " << x << endl ; //we show the x value that they used
        }
        cout << "Would you like to have another guess? (Y/N)" << endl ; //we exit the if statement and see if they want to try to find another root.
        cin >> finding_roots ; //this takes us back to the top of our while loop.
    }
    cout << "The roots you have found are: " << endl ;
    for (double r : roots) {
        cout << r  << ",\t"  ;
    }
    cout << "\n" ;
}

int main () {
    string ultimatum = "D" ; //declaring a variable to initiate a while loop that keeps the person in the program or  the opportunity to leave
    while (ultimatum == "D") { //opening the while loop
        string response; //declaring the variable "response"
        list_options (&response); // we pass the response variable by reference into list_options. The user can decide what function they want to use.

        if (response == "1") { // first if statement for when response is 1 and they want to use arithmetic
            vector <double> results; //declaring a vector called results that holds double values; we can now store the result of our arithmetic in here.
            double num1, num2; //declaring the first two numbers to use in our arithmetic.
            string maths_operator ; //declaring the operator that we will get from user input.
            string continue_response = "B"; //declaring the variable continue response and initializing it at "B"

            while (continue_response != "C") { //we open the while loop with the condition that continue_response is not equal to C (i.e. it equals A or B)

                if (continue_response != "B") { //we then see whether continue_response is not equal to "B" where option B stands for doing a totally new sum and option A is carrying on with the current one.
                                                //we start with continue_response equal to B because it is our first sum.
                    if (continue_response == "A") { //now we see whether continue_response is equal to "A" - provided the user has not chosen the wrong function, this should be true for the first iteration through the while loop.
                        double num_next; //declaring the variable num_next - this will be for when we want to introduce more numbers to our arithmetic.
                        double last_result = results.back(); //here we declare the variable last_result equal to the last number stored in our vector.
                        prepare_subsequent(maths_operator, num_next); //now we introduce our preparation function- this will get the user input.

                        double result; //declaring the variable result so that we can then store it in the vector results
                        if (maths_operator == "+") { //setting up various potential choice outcomes that the user has given us.
                            result = summation(last_result, num_next); //here we call on the summation function and pass last_result, num_next by reference (refer to function at top of code)
                        } else if (maths_operator == "-") {
                            result = subtraction(last_result, num_next);
                        } else if (maths_operator == "*") {
                            result = multiplication(last_result, num_next);
                        } else if (maths_operator == "/") {
                            result = division(last_result, num_next);
                        } else { //this is catching anything else that may have been put through the maths_operator that is invalid (not in list)
                            cout << "Invalid operator. " << endl;
                        }
                        cout << result << endl; //we want to show the user the result they have just got.
                        results.push_back(result); //we take that result and append to the end of the vector
                        continuation(continue_response); //we then call on the continuation function

                    } else {
                        cout << "Invalid choice, choose again: " << endl;
                        cin >> continue_response;
                    }

                } else { //this else statement is for when the user chooses option B- this is set by default on the first iteration through the while loop
                    prepare_arithmetic(maths_operator, num1, num2); //we call on prepare_arithmetic and pass the two numbers by reference
                                                                                             //we want to pass by reference becasue we want the variables num1 and num2 to be changed when they want to do a new equation.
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
                    continuation(continue_response); //this is the same code as before- perhaps could make a void function for it...
                }
            }
            cout << "Here are your results: " ; //printing out results to show the user the result of each equation in order
            for (double r : results) { // we use a for loop that says for each double, declared as r, in the vector results, print it out then put a tab character after it
                cout << r  << "\t" << endl ;
            }

        }

        if (response == "2") { // this is for the quadratic
            double a, b, c ; //declaring variables for the user to determine their values
            quadratic (a, b, c) ; //we pass these variables by reference: a,b,c have alias variables that we want to pass through the quadratic function. If we didn't pass by reference then our program would get a copy of a, b, c and hence not change the original values listed in the void function "quadratic"
        }

        if (response == "3") { //this is for the cubic solver via Newton-Raphson method.
            int max_iter ; //we declare a variable of max_iter (for maximum number of iterations). Sometimes the root is won't converge, and therefore we don't want the program to run forever; rather it will run until we reach the maximum number of iterations.
            cubic_preparation(a, b, c, d) ; //we are passing by reference; we want the variables that we store in a,b,c,d to be passed through cubic_preparation rather than simply taking a copy of the original.
            iterating_cubic_function (max_iter) ; //we now call on the iterating part of the cubic solver.
        }
        cout << "Change function: (Press D if Yes, Press E to leave)" << endl ; //this is the end of our while loop pretty much - we give them the option to choose another function or to leave.
        cin >> ultimatum ;
    }
        cout << "Goodbye." << endl; //always be polite


    return 0;
}




