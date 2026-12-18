#include <iostream>
#include <cmath>
#include <cstring>

using namespace std;

// zadacha 1 vektor int
class vektor {
private:
    int* arr;
    int n;
    int err; // 0 norm, 1 net pamyati, 2 vyhod za granicu
    static int cnt;

public:
    vektor() {
        n = 1;
        err = 0;
        arr = new int[1];
        arr[0] = 0;
        cnt++;
    }

    vektor(int size) {
        n = size;
        err = 0;
        if (n <= 0) {
            arr = 0;
            n = 0;
            err = 2;
        } else {
            arr = new int[n];
            for (int i = 0; i < n; i++) {
                arr[i] = i;
            }
        }
        cnt++;
    }

    vektor(int size, int val) {
        n = size;
        err = 0;
        if (n <= 0) {
            arr = 0;
            n = 0;
            err = 2;
        } else {
            arr = new int[n];
            for (int i = 0; i < n; i++) {
                arr[i] = val;
            }
        }
        cnt++;
    }

    vektor(const vektor& v) {
        n = v.n;
        err = v.err;
        if (n > 0) {
            arr = new int[n];
            for (int i = 0; i < n; i++) {
                arr[i] = v.arr[i];
            }
        } else {
            arr = 0;
        }
        cnt++;
    }

    ~vektor() {
        delete[] arr;
        cnt--;
    }

    // prisvoenie elementa (znachenie po umolchaniyu 0)
    void set(int idx, int val = 0) {
        if (idx < 0 || idx >= n) {
            err = 2;
            return;
        }
        arr[idx] = val;
        err = 0;
    }

    int get(int idx) {
        if (idx < 0 || idx >= n) {
            err = 2;
            return 0;
        }
        err = 0;
        return arr[idx];
    }

    int get_err() { return err; }
    static int get_cnt() { return cnt; }

    void print() {
        for (int i = 0; i < n; i++) {
            cout << arr[i] << " ";
        }
        cout << " (err=" << err << ")" << endl;
    }

    vektor plus(int x) {
        vektor res(n);
        for (int i = 0; i < n; i++) res.arr[i] = arr[i] + x;
        return res;
    }

    vektor minus(int x) {
        vektor res(n);
        for (int i = 0; i < n; i++) res.arr[i] = arr[i] - x;
        return res;
    }

    vektor umn(int x) {
        vektor res(n);
        for (int i = 0; i < n; i++) res.arr[i] = arr[i] * x;
        return res;
    }

    bool bolshe(const vektor& v) {
        int s1 = 0, s2 = 0;
        for (int i = 0; i < n; i++) s1 += arr[i];
        for (int i = 0; i < v.n; i++) s2 += v.arr[i];
        return s1 > s2;
    }

    bool menshe(const vektor& v) {
        int s1 = 0, s2 = 0;
        for (int i = 0; i < n; i++) s1 += arr[i];
        for (int i = 0; i < v.n; i++) s2 += v.arr[i];
        return s1 < s2;
    }

    bool ravno(const vektor& v) {
        if (n != v.n) return false;
        for (int i = 0; i < n; i++) {
            if (arr[i] != v.arr[i]) return false;
        }
        return true;
    }
};
int vektor::cnt = 0;


// zadacha 2 preobrazovanie tipov
class real;

class complx {
public:
    float re, im;
    complx() { re = 0; im = 0; }
    complx(float r, float i = 0) { re = r; im = i; }

    operator float() { return re; }
    operator real();

    void print() {
        cout << re << " + " << im << "i" << endl;
    }
};

class real {
public:
    float x;
    real() { x = 0; }
    real(float v) { x = v; }
    real(complx c) { x = c.re; }

    operator float() { return x; }
    operator complx() { return complx(x, 0); }

    void print() {
        cout << x << endl;
    }
};

complx::operator real() {
    return real(re);
}


// zadacha 3 peregruzka ++
class myint {
public:
    int a;
    myint(int v = 0) { a = v; }

    // prefiks kak metod
    myint& operator++() {
        a++;
        return *this;
    }

    // postfiks kak friend
    friend myint operator++(myint& obj, int);
};

myint operator++(myint& obj, int) {
    myint tmp = obj;
    obj.a++;
    return tmp;
}


// zadacha 4 nasledovanie student
class student {
protected:
    char* name;
    int kurs;
    int id;

public:
    student(const char* s = "noname", int k = 1, int i = 0) {
        kurs = k;
        id = i;
        name = new char[strlen(s) + 1];
        strcpy(name, s);
    }

    student(const student& st) {
        kurs = st.kurs;
        id = st.id;
        name = new char[strlen(st.name) + 1];
        strcpy(name, st.name);
    }

    virtual ~student() {
        delete[] name;
    }

    void set_id(int new_id) { id = new_id; }

    virtual void print() {
        cout << "student: " << name << " kurs: " << kurs << " id: " << id << endl;
    }
};

class diplomnik : public student {
private:
    char* tema;

public:
    diplomnik() : student() {
        tema = new char[10];
        strcpy(tema, "no tema");
    }

    diplomnik(const char* s, int k, int i, const char* t) : student(s, k, i) {
        tema = new char[strlen(t) + 1];
        strcpy(tema, t);
    }

    ~diplomnik() {
        delete[] tema;
    }

    void set_tema(const char* t) {
        delete[] tema;
        tema = new char[strlen(t) + 1];
        strcpy(tema, t);
    }

    void print() {
        cout << "diplomnik: " << name << " kurs: " << kurs << " id: " << id << " tema: " << tema << endl;
    }
};


// zadacha 5 virtualnye funkcii figury
class figura {
public:
    virtual double ploshad() = 0;
    virtual ~figura() {}
};

class pryamoug : public figura {
    double a, b;
public:
    pryamoug(double x, double y) { a = x; b = y; }
    double ploshad() { return a * b; }
};

class krug : public figura {
    double r;
public:
    krug(double rad) { r = rad; }
    double ploshad() { return 3.14 * r * r; }
};

class treug : public figura {
    double a, b;
public:
    treug(double x, double y) { a = x; b = y; }
    double ploshad() { return (a * b) / 2; }
};

class trap : public figura {
    double a, b, h;
public:
    trap(double x, double y, double vis) { a = x; b = y; h = vis; }
    double ploshad() { return (a + b) * h / 2; }
};


int main() {
    cout << "1 vektor:" << endl;
    vektor v1;
    vektor v2(4);
    vektor v3(4, 5);
    v1.print();
    v2.print();
    v3.print();
    v2.set(2, 10);
    v2.print();
    vektor v4 = v2.plus(3);
    v4.print();
    cout << "kolvo obektov: " << vektor::get_cnt() << endl;
    cout << "v3 > v2: " << v3.bolshe(v2) << endl;

    cout << "
2 preobrazovania:" << endl;
    complx c(3.5f, 2.0f);
    float f = c;
    real r = c;
    complx c2 = r;
    c.print();
    cout << "float: " << f << endl;
    r.print();
    c2.print();

    cout << "
3 peregruzka ++:" << endl;
    myint m(10);
    cout << "bylo: " << m.a << endl;
    ++m;
    cout << "posle ++m: " << m.a << endl;
    myint old = m++;
    cout << "posle m++: old=" << old.a << " m=" << m.a << endl;

    cout << "
4 nasledovanie:" << endl;
    diplomnik d("ivanov", 4, 101, "oop c++");
    d.print();
    d.set_tema("neiroseti");
    d.set_id(202);
    d.print();

    cout << "
5 figury:" << endl;
    pryamoug p(3, 4);
    krug k(2);
    treug t(3, 4);
    trap tr(2, 6, 3);
    figura* mas[4] = { &p, &k, &t, &tr };
    for (int i = 0; i < 4; i++) {
        cout << "figura " << i + 1 << " s=" << mas[i]->ploshad() << endl;
    }

    return 0;
}
