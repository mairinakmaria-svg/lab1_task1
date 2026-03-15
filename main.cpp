#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include <cmath>
#include <string>
#include <iomanip>

using namespace std;

const double PI = acos(-1.0);

class Figure {
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual string name() const = 0;
    virtual string info() const = 0;
    virtual ~Figure() = default;
};

class Triangle : public Figure {
private:
    double a, b, c;

public:
    Triangle(double a, double b, double c) : a(a), b(b), c(c) {}

    double perimeter() const override {
        return a + b + c;
    }

    double area() const override {
        double p = perimeter() / 2.0;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }

    string name() const override {
        return "Triangle";
    }

    string info() const override {
        ostringstream out;
        out << "Triangle(" << a << ", " << b << ", " << c << ")";
        return out.str();
    }
};

class Rectangle : public Figure {
private:
    double a, b;

public:
    Rectangle(double a, double b) : a(a), b(b) {}

    double perimeter() const override {
        return 2 * (a + b);
    }

    double area() const override {
        return a * b;
    }

    string name() const override {
        return "Rectangle";
    }

    string info() const override {
        ostringstream out;
        out << "Rectangle(" << a << ", " << b << ")";
        return out.str();
    }
};

class Parallelogram : public Figure {
private:
    double a, b, h;

public:
    Parallelogram(double a, double b, double h) : a(a), b(b), h(h) {}

    double perimeter() const override {
        return 2 * (a + b);
    }

    double area() const override {
        return a * h;
    }

    string name() const override {
        return "Parallelogram";
    }

    string info() const override {
        ostringstream out;
        out << "Parallelogram(" << a << ", " << b << ", " << h << ")";
        return out.str();
    }
};

class Circle : public Figure {
private:
    double r;

public:
    Circle(double r) : r(r) {}

    double perimeter() const override {
        return 2 * PI * r;
    }

    double area() const override {
        return PI * r * r;
    }

    string name() const override {
        return "Circle";
    }

    string info() const override {
        ostringstream out;
        out << "Circle(" << r << ")";
        return out.str();
    }
};

class Trapeze : public Figure {
private:
    double a, b, c, d;

public:
    Trapeze(double a, double b, double c, double d) : a(a), b(b), c(c), d(d) {}

    double perimeter() const override {
        return a + b + c + d;
    }

    double area() const override {
        double delta = fabs(a - b);
        double x = (c * c - d * d + delta * delta) / (2.0 * delta);
        double h = sqrt(c * c - x * x);
        return (a + b) * h / 2.0;
    }

    string name() const override {
        return "Trapeze";
    }

    string info() const override {
        ostringstream out;
        out << "Trapeze(" << a << ", " << b << ", " << c << ", " << d << ")";
        return out.str();
    }
};

shared_ptr<Figure> createFigureFromLine(const string& line) {
    stringstream ss(line);
    string type;
    ss >> type;

    if (type == "Triangle") {
        double a, b, c;
        ss >> a >> b >> c;
        return make_shared<Triangle>(a, b, c);
    }
    else if (type == "Rectangle") {
        double a, b;
        ss >> a >> b;
        return make_shared<Rectangle>(a, b);
    }
    else if (type == "Parallelogram") {
        double a, b, h;
        ss >> a >> b >> h;
        return make_shared<Parallelogram>(a, b, h);
    }
    else if (type == "Circle") {
        double r;
        ss >> r;
        return make_shared<Circle>(r);
    }
    else if (type == "Trapeze") {
        double a, b, c, d;
        ss >> a >> b >> c >> d;
        return make_shared<Trapeze>(a, b, c, d);
    }

    return nullptr;
}

vector<shared_ptr<Figure>> readFiguresFromFile(const string& filename) {
    ifstream fin(filename);
    vector<shared_ptr<Figure>> figures;
    string line;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        auto fig = createFigureFromLine(line);
        if (fig != nullptr) {
            figures.push_back(fig);
        }
    }

    return figures;
}

int main() {
    string filename;
    cout << "Enter input file name: ";
    cin >> filename;

    vector<shared_ptr<Figure>> figures = readFiguresFromFile(filename);

    if (figures.empty()) {
        cout << "No figures found" << endl;
        return 0;
    }

    auto maxAreaFigure = figures[0];
    auto maxPerimeterFigure = figures[0];

    for (const auto& fig : figures) {
        if (fig->area() > maxAreaFigure->area()) {
            maxAreaFigure = fig;
        }
        if (fig->perimeter() > maxPerimeterFigure->perimeter()) {
            maxPerimeterFigure = fig;
        }
    }

    cout << fixed << setprecision(3);

    cout << "Figure with max area: " << maxAreaFigure->info()
         << ", area = " << maxAreaFigure->area() << endl;

    cout << "Figure with max perimeter: " << maxPerimeterFigure->info()
         << ", perimeter = " << maxPerimeterFigure->perimeter() << endl;

    return 0;
}
