//Задание 1

#include <iostream>
#include <cmath>
using namespace std;

class Equation {
public:
    virtual void Solve() = 0; 
    virtual ~Equation() {}
};

class Linear : public Equation {
    double a, b;
public:
    Linear(double a, double b) : a(a), b(b) {}

    void Solve() override {
        if (a == 0) {
            cout << "The example has no answer or infinity\n";
        }
        else {
            double x = -b / a;
            cout << "Linear equation: x = " << x << endl;
        }
    }
};

class Quadratic : public Equation {
    double a, b, c;
public:
    Quadratic(double a, double b, double c) : a(a), b(b), c(c) {}

    void Solve() override {
        double D = b * b - 4 * a * c;

        if (D > 0) {
            double x1 = (-b + sqrt(D)) / (2 * a);
            double x2 = (-b - sqrt(D)) / (2 * a);
            cout << "Two roots: " << x1 << " і " << x2 << endl;
        }
        else if (D == 0) {
            double x = -b / (2 * a);
            cout << "One root: " << x << endl;
        }
        else {
            cout << "No active roots\n";
        }
    }
};

int main() {
    Equation* eq1 = new Linear(2, -4);
    Equation* eq2 = new Quadratic(1, -3, 2);

    eq1->Solve();
    eq2->Solve();

    delete eq1;
    delete eq2;

    return 0;
}





//Задание 2
#include <iostream>
#include <fstream>
using namespace std;

class Shape {
public:
    virtual void Show() = 0;
    virtual void Save(ofstream& out) = 0;
    virtual void Load(ifstream& in) = 0;
    virtual ~Shape() {}
};

class Square : public Shape {
    int x, y, side;
public:
    Square(int x = 0, int y = 0, int s = 0) :x(x), y(y), side(s) {}

    void Show() override {
        cout << "Square: x=" << x << " y=" << y << " side=" << side << endl;
    }

    void Save(ofstream& out) override {
        out << "Square " << x << " " << y << " " << side << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> side;
    }
};

class Rectangle : public Shape {
    int x, y, w, h;
public:
    Rectangle(int x = 0, int y = 0, int w = 0, int h = 0) :x(x), y(y), w(w), h(h) {}

    void Show() override {
        cout << "Rectangle: x=" << x << " y=" << y
            << " w=" << w << " h=" << h << endl;
    }

    void Save(ofstream& out) override {
        out << "Rectangle " << x << " " << y << " " << w << " " << h << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> w >> h;
    }
};

class Circle : public Shape {
    int x, y, r;
public:
    Circle(int x = 0, int y = 0, int r = 0) :x(x), y(y), r(r) {}

    void Show() override {
        cout << "Circle: x=" << x << " y=" << y << " r=" << r << endl;
    }

    void Save(ofstream& out) override {
        out << "Circle " << x << " " << y << " " << r << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> r;
    }
};

class Ellipse : public Shape {
    int x, y, w, h;
public:
    Ellipse(int x = 0, int y = 0, int w = 0, int h = 0) :x(x), y(y), w(w), h(h) {}

    void Show() override {
        cout << "Ellipse: x=" << x << " y=" << y
            << " w=" << w << " h=" << h << endl;
    }

    void Save(ofstream& out) override {
        out << "Ellipse " << x << " " << y << " " << w << " " << h << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> w >> h;
    }
};

int main() {
    Shape* shapes[4];

    shapes[0] = new Square(1, 2, 5);
    shapes[1] = new Rectangle(0, 0, 10, 5);
    shapes[2] = new Circle(3, 3, 7);
    shapes[3] = new Ellipse(2, 2, 8, 4);

    ofstream out("shapes.txt");
    for (int i = 0; i < 4; i++)
        shapes[i]->Save(out);
    out.close();

    for (int i = 0; i < 4; i++)
        delete shapes[i];

    ifstream in("shapes.txt");
    Shape* loaded[4];

    string type;
    for (int i = 0; i < 4; i++) {
        in >> type;

        if (type == "Square") loaded[i] = new Square();
        else if (type == "Rectangle") loaded[i] = new Rectangle();
        else if (type == "Circle") loaded[i] = new Circle();
        else if (type == "Ellipse") loaded[i] = new Ellipse();

        loaded[i]->Load(in);
    }

    in.close();

    cout << "\nDownloaded figures:\n";
    for (int i = 0; i < 4; i++) {
        loaded[i]->Show();
        delete loaded[i];
    }

    return 0;
}