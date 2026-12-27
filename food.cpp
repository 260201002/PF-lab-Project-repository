#include <GL/glut.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

// CONSTANTS
const int MENU_SIZE = 6;
const int MAX_ORDERS = 20;
const double DELIVERY_CHARGE = 150;
const double FREE_DELIVERY_LIMIT = 2000;

// STRUCTURES
struct FoodItem {
    int code;
    string name;
    double price;
};

struct Customer {
    int id;
    string name;
    string phone;
    string address;
};

struct Order {
    int orderId;
    string foodName;
    int quantity;
    double price;
    double totalPrice;
};

// GLOBAL VARIABLES
FoodItem menu[MENU_SIZE];
Order orders[MAX_ORDERS];
Customer customer;

int orderCount = 0;
int customerCounter = 100;
int orderCounter = 1000;

int screen = 0;
int activeField = 0;

int quantities[MENU_SIZE] = {0};

string fields[3];
string message = "";

// LOAD FOOD MENU
void loadMenu() {
    menu[0] = {1, "Burger", 350};
    menu[1] = {2, "Pizza", 1200};
    menu[2] = {3, "Biryani", 450};
    menu[3] = {4, "Sandwich", 250};
    menu[4] = {5, "Fries", 200};
    menu[5] = {6, "Cold Drink", 100};
}

// DRAW TEXT
void text(float x, float y, string s,
          void* font = GLUT_BITMAP_HELVETICA_18) {

    glRasterPos2f(x, y);

    for (char c : s) {
        glutBitmapCharacter(font, c);
    }
}

// DRAW RECTANGLE
void rectangle(float x, float y, float w, float h,
               float r, float g, float b) {

    glColor3f(r, g, b);

    glBegin(GL_QUADS);

    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);

    glEnd();
}

// DRAW BUTTON
void button(float x, float y, float w, float h,
            string label) {

    rectangle(x, y, w, h, 0.65, 0.43, 0.15);

    glColor3f(1, 1, 1);

    text(x + 15, y + h / 2 + 5, label);
}

// BACKGROUND
void background() {

    rectangle(0, 0, 1000, 700,
              0.08, 0.09, 0.11);

    rectangle(0, 0, 1000, 85,
              0.12, 0.13, 0.15);

    glColor3f(0.90, 0.72, 0.40);

    text(35, 45, "FOOD DELIVERY SYSTEM");
}

// HEADING
void heading(string title) {

    glColor3f(0.88, 0.68, 0.35);

    text(60, 55, title);
}

// DISPLAY MESSAGE
void showMessage(string msg) {

    glColor3f(1, 0.7, 0.3);

    text(250, 670, msg);
}

// CALCULATE SUBTOTAL
double subtotal() {

    double total = 0;

    for (int i = 0; i < orderCount; i++) {
        total += orders[i].totalPrice;
    }

    return total;
}

// CALCULATE DELIVERY
double delivery() {

    if (subtotal() >= FREE_DELIVERY_LIMIT) {
        return 0;
    }

    return DELIVERY_CHARGE;
}

// ADD FOOD
void addFood(int index) {

    if (quantities[index] == 0) {

        if (orderCount >= MAX_ORDERS) {
            message = "Maximum order limit reached!";
            return;
        }

        orders[orderCount].orderId = orderCounter;
        orders[orderCount].foodName = menu[index].name;
        orders[orderCount].quantity = 1;
        orders[orderCount].price = menu[index].price;
        orders[orderCount].totalPrice = menu[index].price;

        orderCount++;
    }

    else {

        for (int i = 0; i < orderCount; i++) {

            if (orders[i].foodName == menu[index].name) {

                orders[i].quantity++;

                orders[i].totalPrice =
                    orders[i].quantity * orders[i].price;

                break;
            }
        }
    }

    quantities[index]++;

    message = menu[index].name + " added to cart!";
}

// RESET ORDER
void resetOrder() {

    orderCount = 0;

    for (int i = 0; i < MENU_SIZE; i++) {
        quantities[i] = 0;
    }

    fields[0] = "";
    fields[1] = "";
    fields[2] = "";

    customer.name = "";
    customer.phone = "";
    customer.address = "";

    activeField = 0;
    message = "";
}

// HOME SCREEN
void homeScreen() {

    background();

    glColor3f(1, 1, 1);

    text(250, 230,
         "WELCOME TO OUR FOOD DELIVERY SYSTEM",
         GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(0.8, 0.8, 0.8);

    text(320, 280,
         "Fresh Food Delivered To Your Door");

    button(390, 350, 220, 55, "START ORDER");

    glColor3f(0.8, 0.8, 0.8);

    text(390, 470, "Press ESC to return to Home");
}

// FOOD MENU SCREEN
void menuScreen() {

    background();

    heading("OUR FOOD MENU");

    for (int i = 0; i < MENU_SIZE; i++) {

        int col = i % 2;
        int row = i / 2;

        float x = 70 + col * 460;
        float y = 130 + row * 165;

        rectangle(x, y, 400, 135,
                  0.16, 0.17, 0.19);

        glColor3f(1, 1, 1);

        text(x + 20, y + 35, menu[i].name);

        stringstream price;
        price << "Rs. " << menu[i].price;

        text(x + 20, y + 70, price.str());

        stringstream qty;
        qty << "Quantity: " << quantities[i];

        text(x + 20, y + 105, qty.str());

        button(x + 255, y + 40, 120, 45, "ADD +");
    }

    button(720, 640, 190, 45, "VIEW CART");

    button(70, 640, 170, 45, "HOME");

    showMessage(message);
}

// CUSTOMER INFORMATION SCREEN
void customerScreen() {

    background();

    heading("CUSTOMER INFORMATION");

    string labels[3] = {
        "Enter Name:",
        "Enter Phone:",
        "Enter Address:"
    };

    for (int i = 0; i < 3; i++) {

        glColor3f(1, 1, 1);

        text(180, 180 + i * 100, labels[i]);

        if (activeField == i) {

            rectangle(180, 195 + i * 100,
                      600, 45, 0.35, 0.25, 0.15);
        }

        else {

            rectangle(180, 195 + i * 100,
                      600, 45, 0.18, 0.19, 0.20);
        }

        string displayText = fields[i];

        if (displayText.empty()) {
            displayText = "Click here to type...";
        }

        text(200, 223 + i * 100, displayText);
    }

    button(390, 570, 220, 50, "CONTINUE");

    showMessage(message);
}

// CART SCREEN
void cartScreen() {

    background();

    heading("YOUR SHOPPING CART");

    glColor3f(1, 1, 1);

    text(80, 120, "Food Item");
    text(420, 120, "Quantity");
    text(650, 120, "Total (Rs)");

    for (int i = 0; i < orderCount; i++) {

        int y = 165 + i * 45;

        text(80, y, orders[i].foodName);

        stringstream q, p;

        q << orders[i].quantity;

        p << fixed << setprecision(2)
          << orders[i].totalPrice;

        text(420, y, q.str());

        text(650, y, p.str());
    }

    stringstream s;
    s << fixed << setprecision(2) << subtotal();

    text(80, 550, "Subtotal: Rs. " + s.str());

    button(70, 630, 180, 45, "BACK TO MENU");

    button(720, 630, 190, 45, "GENERATE BILL");

    showMessage(message);
}

// BILL SCREEN
void billScreen() {

    background();

    heading("ORDER SUMMARY & BILL");

    glColor3f(1, 1, 1);

    text(80, 120, "Customer: " + customer.name);

    text(80, 155, "Phone: " + customer.phone);

    text(80, 190, "Address: " + customer.address);

    text(80, 250, "Food Item");
    text(420, 250, "Quantity");
    text(650, 250, "Total");

    for (int i = 0; i < orderCount; i++) {

        int y = 295 + i * 40;

        stringstream q, p;

        q << orders[i].quantity;

        p << fixed << setprecision(2)
          << orders[i].totalPrice;

        text(80, y, orders[i].foodName);

        text(420, y, q.str());

        text(650, y, p.str());
    }

    stringstream s, d, f;

    s << fixed << setprecision(2) << subtotal();

    d << fixed << setprecision(2) << delivery();

    f << fixed << setprecision(2)
      << subtotal() + delivery();

    text(80, 535, "Subtotal: Rs. " + s.str());

    text(80, 565, "Delivery: Rs. " + d.str());

    glColor3f(0.9, 0.7, 0.35);

    text(80, 605, "FINAL BILL: Rs. " + f.str());

    if (delivery() == 0) {
        glColor3f(0.3, 1, 0.4);
        text(450, 605, "FREE DELIVERY!");
    }

    button(720, 630, 190, 45, "NEW ORDER");
}

// DISPLAY FUNCTION
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    if (screen == 0) {
        homeScreen();
    }

    else if (screen == 1) {
        menuScreen();
    }

    else if (screen == 2) {
        customerScreen();
    }

    else if (screen == 3) {
        cartScreen();
    }

    else if (screen == 4) {
        billScreen();
    }

    glutSwapBuffers();
}

// MOUSE FUNCTION
void mouse(int btn, int state, int x, int y) {

    if (btn != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }

    // HOME SCREEN
    if (screen == 0) {

        if (x >= 390 && x <= 610 &&
            y >= 350 && y <= 405) {

            screen = 2;
            message = "";
        }
    }

    // FOOD MENU SCREEN
    else if (screen == 1) {

        for (int i = 0; i < MENU_SIZE; i++) {

            int col = i % 2;
            int row = i / 2;

            int bx = 70 + col * 460 + 255;
            int by = 130 + row * 165 + 40;

            if (x >= bx && x <= bx + 120 &&
                y >= by && y <= by + 45) {

                addFood(i);
                break;
            }
        }

        // VIEW CART
        if (x >= 720 && x <= 910 &&
            y >= 640 && y <= 685) {

            screen = 3;
            message = "";
        }

        // HOME
        else if (x >= 70 && x <= 240 &&
                 y >= 640 && y <= 685) {

            screen = 0;
            message = "";
        }
    }

    // CUSTOMER SCREEN
    else if (screen == 2) {

        // SELECT INPUT FIELD
        if (x >= 180 && x <= 780) {

            for (int i = 0; i < 3; i++) {

                int by = 195 + i * 100;

                if (y >= by && y <= by + 45) {

                    activeField = i;
                    message = "";
                    break;
                }
            }
        }

        // CONTINUE BUTTON
        if (x >= 390 && x <= 610 &&
            y >= 570 && y <= 620) {

            if (fields[0].empty() ||
                fields[1].empty() ||
                fields[2].empty()) {

                message = "Please complete all fields!";
            }

            else {

                customerCounter++;

                customer.id = customerCounter;
                customer.name = fields[0];
                customer.phone = fields[1];
                customer.address = fields[2];

                screen = 1;
                message = "Select your favourite food!";
            }
        }
    }

    // CART SCREEN
    else if (screen == 3) {

        if (y >= 630 && y <= 675) {

            // BACK TO MENU
            if (x >= 70 && x <= 250) {

                screen = 1;
                message = "";
            }

            // GENERATE BILL
            else if (x >= 720 && x <= 910) {

                if (orderCount > 0) {

                    orderCounter++;

                    for (int i = 0; i < orderCount; i++) {
                        orders[i].orderId = orderCounter;
                    }

                    screen = 4;
                    message = "";
                }

                else {
                    message = "Your cart is empty!";
                }
            }
        }
    }

    // BILL SCREEN
    else if (screen == 4) {

        if (x >= 720 && x <= 910 &&
            y >= 630 && y <= 675) {

            resetOrder();

            screen = 0;
        }
    }

    glutPostRedisplay();
}

// KEYBOARD FUNCTION
void keyboard(unsigned char key, int x, int y) {

    if (screen == 2) {

        // ENTER = NEXT FIELD
        if (key == 13) {

            if (activeField < 2) {
                activeField++;
            }
        }

        // BACKSPACE
        else if (key == 8 || key == 127) {

            if (!fields[activeField].empty()) {
                fields[activeField].pop_back();
            }
        }

        // NORMAL TEXT INPUT
        else if (key >= 32 && key <= 126) {

            if (fields[activeField].length() < 70) {
                fields[activeField] += key;
            }
        }
    }

    // ESC = HOME
    if (key == 27) {

        screen = 0;
        message = "";
    }

    glutPostRedisplay();
}

// MAIN FUNCTION
int main(int argc, char** argv) {

    loadMenu();

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 700);

    glutInitWindowPosition(100, 50);

    glutCreateWindow("Food Delivery Management System");

    glClearColor(0.08, 0.09, 0.11, 1);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0, 1000, 700, 0);

    glutDisplayFunc(display);

    glutMouseFunc(mouse);

    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
