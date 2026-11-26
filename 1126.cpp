// ============================================================================
//  第3章 类和对象 · 实验任务整合版（单文件，菜单式运行）
//  任务一 Date / 任务二 Triangle / 任务三 MyArray / 任务四 Point
//  编译：g++ -std=c++11 -o exp3 类和对象_四任务整合.cpp
//        cl /EHsc /utf-8 类和对象_四任务整合.cpp
// ============================================================================
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
using namespace std;

// ============================ 任务一：日期类 Date ============================
class Date {
private:
    int year, month, day;

    bool isLeap(int y) const {                        // 闰年判定
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    int daysInMonth(int y, int m) const {
        static const int days[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if (m == 2 && isLeap(y)) return 29;
        return days[m];
    }

    bool isValid(int y, int m, int d) const {
        if (y < 1 || y > 9999) return false;
        if (m < 1 || m > 12) return false;
        if (d < 1 || d > daysInMonth(y, m)) return false;
        return true;
    }

public:
    Date(int y = 1900, int m = 1, int d = 1) : year(y), month(m), day(d) {   // 初始化列表
        if (!isValid(year, month, day)) {
            cout << "Error: invalid date, set to 1900-01-01" << endl;
            year = 1900; month = 1; day = 1;
        }
    }

    void Init(int y, int m, int d) {                  // 需显式调用，可与构造对比
        if (!isValid(y, m, d)) {
            cout << "Error: invalid date, keep "
                << year << "-" << month << "-" << day << endl;
            return;
        }
        year = y; month = m; day = d;
    }

    int getYear()  const { return year; }
    int getMonth() const { return month; }
    int getDay()   const { return day; }

    void setYear(int y) {
        if (y < 1 || y > 9999) { cout << "Error: invalid year" << endl; return; }
        year = y;
        if (day > daysInMonth(year, month)) day = daysInMonth(year, month);
    }
    void setMonth(int m) {
        if (m < 1 || m > 12) { cout << "Error: invalid month" << endl; return; }
        month = m;
        if (day > daysInMonth(year, month)) day = daysInMonth(year, month);
    }
    void setDay(int d) {
        if (d < 1 || d > daysInMonth(year, month)) { cout << "Error: invalid day" << endl; return; }
        day = d;
    }

    void display() const {
        cout << setfill('0') << setw(4) << year << "-"
            << setw(2) << month << "-"
            << setw(2) << day << setfill(' ');
    }

    int calWeekday() const {                          // 基姆拉尔森公式，0=星期日
        int y = year, m = month, d = day;
        if (m == 1 || m == 2) { m += 12; y--; }
        return (d + 2 * m + 3 * (m + 1) / 5 + y + y / 4 - y / 100 + y / 400 + 1) % 7;
    }

    bool isLeapYear() const { return isLeap(year); }

    void nextDay() {                                  // 明日日期（选做）
        if (day < daysInMonth(year, month)) { ++day; return; }
        day = 1;
        if (month < 12) { ++month; return; }
        month = 1;
        ++year;
    }
};

// ========================== 任务二：三角形类 Triangle ==========================
class Triangle {
private:
    double a, b, c;
public:
    Triangle(double x = 1, double y = 1, double z = 1) : a(x), b(y), c(z) {}

    void Init(double x, double y, double z) { a = x; b = y; c = z; }

    bool isTriangle() const {
        return a > 0 && b > 0 && c > 0 &&
            a + b > c && a + c > b && b + c > a;
    }

    double getSideA() const { return a; }
    double getSideB() const { return b; }
    double getSideC() const { return c; }

    void setSideA(double v) {
        if (v <= 0) { cout << "Error: side must be positive" << endl; return; }
        a = v;
    }
    void setSideB(double v) {
        if (v <= 0) { cout << "Error: side must be positive" << endl; return; }
        b = v;
    }
    void setSideC(double v) {
        if (v <= 0) { cout << "Error: side must be positive" << endl; return; }
        c = v;
    }

    double perimeter() const { return a + b + c; }

    double area() const {                             // 海伦公式
        if (!isTriangle()) {
            cout << "Error: cannot form a triangle" << endl;
            return 0.0;
        }
        double p = (a + b + c) / 2.0;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }

    int typeTriangle() const {
        if (!isTriangle()) return 0;
        double x = a, y = b, z = c;
        if (x > z) { double t = x; x = z; z = t; }     // 让 z 成为最长边
        if (y > z) { double t = y; y = z; z = t; }
        double diff = x * x + y * y - z * z;
        if (fabs(diff) < 1e-6) return 1;               // 直角
        return (diff > 0) ? 2 : 3;                     // 锐角 / 钝角
    }

    static const char* typeName(int type) {
        switch (type) {
        case 1: return "直角三角形";
        case 2: return "锐角三角形";
        case 3: return "钝角三角形";
        default: return "不构成三角形";
        }
    }

    void display() const {
        if (!isTriangle()) {
            cout << "Error: cannot form a triangle" << endl;
            return;
        }
        cout << fixed << setprecision(2);
        cout << "Sides: " << a << " " << b << " " << c << endl;
        cout << "Perimeter: " << perimeter() << endl;
        cout << "Area: " << area() << endl;
        cout << "Type: " << typeName(typeTriangle()) << endl;
    }
};

// ==================== 任务三：动态整型数组类 MyArray ====================
class MyArray {
private:
    int* p;                        // 动态数组首地址
    int  N;                        // 元素个数

    int opLength(const MyArray& other) const {      // 长度不一致时按较短的计算
        if (N != other.N)
            cout << "Warning: different sizes (" << N << " vs " << other.N
            << "), use the shorter one" << endl;
        return (N < other.N) ? N : other.N;
    }

public:
    MyArray() : p(nullptr), N(0) {}

    MyArray(int n, int value = 0) : p(nullptr), N(0) {
        if (n <= 0) return;
        N = n;
        p = new int[N];
        for (int i = 0; i < N; ++i) p[i] = value;
    }

    MyArray(const MyArray& other) : p(nullptr), N(other.N) {   // 拷贝构造：深拷贝
        if (N > 0) {
            p = new int[N];
            for (int i = 0; i < N; ++i) p[i] = other.p[i];
        }
    }

    MyArray& operator=(const MyArray& other) {     // 赋值：自赋值保护 + 深拷贝
        if (this == &other) return *this;
        delete[] p;
        N = other.N;
        p = (N > 0) ? new int[N] : nullptr;
        for (int i = 0; i < N; ++i) p[i] = other.p[i];
        return *this;
    }

    ~MyArray() {                                   // 析构：释放并置空
        delete[] p;
        p = nullptr;
        N = 0;
    }

    int size() const { return N; }

    int get(int index) const {
        if (index < 0 || index >= N) {
            cout << "Error: index " << index << " out of range [0, " << N - 1 << "]" << endl;
            return 0;
        }
        return p[index];
    }

    void set(int index, int value) {
        if (index < 0 || index >= N) {
            cout << "Error: index " << index << " out of range [0, " << N - 1 << "]" << endl;
            return;
        }
        p[index] = value;
    }

    void display() const {
        cout << "{";
        for (int i = 0; i < N; ++i) {
            if (i > 0) cout << ", ";
            cout << p[i];
        }
        cout << "}";
    }

    MyArray merge(const MyArray& other) const {
        MyArray result(N + other.N);
        for (int i = 0; i < N; ++i) result.p[i] = p[i];
        for (int i = 0; i < other.N; ++i) result.p[N + i] = other.p[i];
        return result;
    }

    MyArray add(const MyArray& other) const {
        int len = opLength(other);
        MyArray result(len);
        for (int i = 0; i < len; ++i) result.p[i] = p[i] + other.p[i];
        return result;
    }

    MyArray subtract(const MyArray& other) const {
        int len = opLength(other);
        MyArray result(len);
        for (int i = 0; i < len; ++i) result.p[i] = p[i] - other.p[i];
        return result;
    }

    MyArray multiply(const MyArray& other) const {
        int len = opLength(other);
        MyArray result(len);
        for (int i = 0; i < len; ++i) result.p[i] = p[i] * other.p[i];
        return result;
    }

    MyArray divide(const MyArray& other) const {
        int len = opLength(other);
        MyArray result(len);
        for (int i = 0; i < len; ++i) {
            if (other.p[i] == 0) {
                cout << "Warning: divisor is 0 at index " << i << ", result set to 0" << endl;
                result.p[i] = 0;
            }
            else {
                result.p[i] = p[i] / other.p[i];
            }
        }
        return result;
    }
};

// ====================== 任务四：空间点类 Point（友元） ======================
class Point {
private:
    double x, y, z;
public:
    Point(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}

    void Init(double x, double y, double z) { this->x = x; this->y = y; this->z = z; }

    double getX() const { return x; }
    double getY() const { return y; }
    double getZ() const { return z; }

    void setX(double v) { x = v; }
    void setY(double v) { y = v; }
    void setZ(double v) { z = v; }

    void display() const {
        cout << fixed << setprecision(2) << "(" << x << ", " << y << ", " << z << ")";
    }

    double distanceTo(const Point& other) const {       // 成员函数写法（对比用）
        double dx = x - other.x, dy = y - other.y, dz = z - other.z;
        return sqrt(dx * dx + dy * dy + dz * dz);
    }

    friend double euclideanDistance(const Point& a, const Point& b);
    friend double manhattanDistance(const Point& a, const Point& b);
    friend double chebyshevDistance(const Point& a, const Point& b);
    friend Point  midpoint(const Point& a, const Point& b);
};

double euclideanDistance(const Point& a, const Point& b) {
    double dx = fabs(a.x - b.x), dy = fabs(a.y - b.y), dz = fabs(a.z - b.z);
    return sqrt(dx * dx + dy * dy + dz * dz);
}

double manhattanDistance(const Point& a, const Point& b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y) + fabs(a.z - b.z);
}

double chebyshevDistance(const Point& a, const Point& b) {
    double dx = fabs(a.x - b.x), dy = fabs(a.y - b.y), dz = fabs(a.z - b.z);
    return fmax(dx, fmax(dy, dz));
}

Point midpoint(const Point& a, const Point& b) {
    return Point((a.x + b.x) / 2.0, (a.y + b.y) / 2.0, (a.z + b.z) / 2.0);
}

// ================================ 各任务演示 ================================
static void demoDate() {
    int y, m, d;
    cout << "请输入年月日（如 2026 11 24）：";
    if (!(cin >> y >> m >> d)) return;

    Date today(y, m, d);
    static const char* WEEK_NAME[7] = { "星期日", "星期一", "星期二", "星期三",
                                       "星期四", "星期五", "星期六" };

    cout << "Date: "; today.display(); cout << endl;
    cout << "Weekday: " << WEEK_NAME[today.calWeekday()] << endl;
}

static void demoTriangle() {
    double x, y, z;
    cout << "请输入三条边长（如 3 4 5）：";
    if (!(cin >> x >> y >> z)) return;

    Triangle t(x, y, z);
    t.display();
}

static void printArray(const char* label, const MyArray& arr) {
    cout << label << " = ";
    arr.display();
    cout << endl;
}

static void demoMyArray() {
    MyArray A(3);                       // A = {6, 8, 9}
    A.set(0, 6); A.set(1, 8); A.set(2, 9);

    MyArray B(3);                       // B = {3, 2, 4}
    B.set(0, 3); B.set(1, 2); B.set(2, 4);

    printArray("A", A);
    printArray("B", B);
    printArray("A merge B", A.merge(B));
    printArray("A + B", A.add(B));
    printArray("A - B", A.subtract(B));
    printArray("A * B", A.multiply(B));
    printArray("A / B", A.divide(B));

    // 长度不一致：按较短长度计算
    cout << endl;
    MyArray C(3);
    C.set(0, 1); C.set(1, 2); C.set(2, 3);
    MyArray D(2);
    D.set(0, 4); D.set(1, 5);

    printArray("C", C);
    printArray("D", D);
    printArray("C + D", C.add(D));

    // 深拷贝验证：修改副本不影响原对象
    cout << endl;
    MyArray E = A;
    E.set(0, 100);
    printArray("A", A);
    printArray("E", E);
}

static void demoPoint() {
    double x1, y1, z1, x2, y2, z2;
    cout << "请输入 A、B 两点坐标（如 0 0 0 3 4 12）：";
    if (!(cin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2)) return;

    Point A(x1, y1, z1), B(x2, y2, z2);
    cout << fixed << setprecision(2);

    cout << "A = "; A.display(); cout << endl;
    cout << "B = "; B.display(); cout << endl;
    cout << "Euclidean distance: " << euclideanDistance(A, B) << endl;
    cout << "Manhattan distance: " << manhattanDistance(A, B) << endl;
    cout << "Chebyshev distance: " << chebyshevDistance(A, B) << endl;
    cout << "Midpoint: "; midpoint(A, B).display(); cout << endl;
}

static void showMenu() {
    cout << "\n=========== 第3章 类和对象 实验 ===========\n"
        "  1. 任务一：日期类 Date\n"
        "  2. 任务二：三角形类 Triangle\n"
        "  3. 任务三：动态整型数组类 MyArray\n"
        "  4. 任务四：空间点类 Point（友元函数）\n"
        "  0. 退出\n"
        "请选择（0-4）：";
}

int main() {
    while (true) {
        showMenu();
        int choice;
        if (!(cin >> choice)) break;

        switch (choice) {
        case 1: demoDate();     break;
        case 2: demoTriangle(); break;
        case 3: demoMyArray();  break;
        case 4: demoPoint();    break;
        case 0: cout << "程序结束。" << endl; return 0;
        default: cout << "无效选项，请重新输入。" << endl; break;
        }
    }
    return 0;
}
