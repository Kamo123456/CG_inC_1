// CG_inC_1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

using namespace std;

double precision = 0.00001;

size_t vertInitNum;

struct Point {
    double X;
    double Y;
};

Point operator+(const Point& a, const Point& b) {
    return { a.X + b.X, a.Y + b.Y };
}
Point operator-(const Point& a, const Point& b) {
    return { a.X - b.X, a.Y - b.Y };
}
Point operator-(const Point& a) {
    return { -a.X, -a.Y};
}
double operator*(const Point& a, const Point& b) {
    return  a.X * b.Y - a.Y * b.X;
}
bool operator==(const Point& a, const Point& b) {
    return abs(a.X - b.X) < precision && abs(a.Y - b.Y) < precision;
}

struct Vertex {
    int vertNum;
    Point point;
    bool isEar;
    Vertex* prev;
    Vertex* next;
};


vector<Vertex> vertexes;


int ProdInt(Point A, Point B, Point C) {
    Point vectorAB = B - A;
    Point vectorAC = C - A;
    double vectProd = vectorAB * vectorAC;
    return vectProd > precision ? 1 : (vectProd < -precision ? -1 : 0);
}


bool InCone(const Vertex& a, const Vertex& b) {
    Point A = a.point;
    Point B = b.point;

    // points A1, A, A2 are on polyline
    Point A1 = a.prev->point;
    Point A2 = a.next->point;
    int A1AA2 = ProdInt(A, A2, A1);
    if (A1AA2 != -1) return ProdInt(A, B, A1) == 1 && ProdInt(A, A2, B) == 1;
    else return !(ProdInt(A, A1, B) == 1 && ProdInt(A, B, A2) == 1);       
    
}

bool BetweenCollinear(Point A, Point B, Point Check) {
    if (A.X != B.X) return (A.X <= Check.X && Check.X <= B.X)
        || (A.X >= Check.X && Check.X >= B.X);
    else return (A.Y <= Check.Y && Check.Y <= B.Y)
        || (A.Y >= Check.Y && Check.Y >= B.Y);
}

bool Intersected(Point A, Point B, Point C, Point D) {
    int ALR1 = ProdInt(A, B, C);
    int ALR2 = ProdInt(A, B, D);
    int CLR1 = ProdInt(C, D, A);
    int CLR2 = ProdInt(C, D, B);
    if (ALR1 == 0) return BetweenCollinear(A, B, C);
    if (ALR2 == 0) return BetweenCollinear(A, B, D);
    if (CLR1 == 0) return BetweenCollinear(C, D, A);
    if (CLR2 == 0) return BetweenCollinear(C, D, B);
    return ALR1 * ALR2 == -1 && CLR1 * CLR2 == -1;
}

bool IsEar(const Vertex& vert) {
    Vertex* prev = vert.prev;
    Vertex* next = vert.next;
    // check convex vertex
    if (ProdInt(vert.point, next->point, prev->point) != 1) return false;
    // check inCone both sides
    if (!InCone(*prev, *next) || !InCone(*next, *prev)) return false;

    size_t n = vertexes.size();
    for (size_t i = 0; i < n; i++)
    {
        Vertex* curVert = &vertexes[i];
        Vertex* nextVert = curVert->next;
        if (curVert == prev || curVert == next || 
            nextVert == prev || nextVert == next)
            continue;
        // if they are intersected
        if (Intersected(prev->point, next->point, curVert->point, nextVert->point))
            return false;
    }
    return true;
}

void Read(){
    
    ifstream file("polyline.txt");
    if (file.is_open()) {
        int n=0;
        double x, y;
        while (file>>x>>y)
        {
            Vertex vert;
            vert.vertNum = n;
            vert.point = Point(x, y);
            vert.isEar = false;
            vertexes.push_back(vert);
            ++n;
        }
        vertInitNum = vertexes.size();
        if (vertexes.size() < 3) {
            file.close();
            throw invalid_argument("количество вершин меньше 3");
        }

        for (size_t i = 0; i < vertInitNum; i++)
        {
            if (i == 0) {
                vertexes[i].prev = &vertexes[vertInitNum - 1];
                vertexes[i].next = &vertexes[i+1];
            }
            else if (i == vertInitNum - 1) {
                vertexes[i].prev = &vertexes[vertInitNum - 2];
                vertexes[i].next = &vertexes[0];
            }
            else {
                vertexes[i].prev = &vertexes[i - 1];
                vertexes[i].next = &vertexes[i + 1];
            }
        }
        
    file.close();
    }
    else throw invalid_argument("файл \" polyline.txt\" не открылся");
}


vector<pair<int, int>> Triangulation() {
    size_t n = vertexes.size();

    vector<pair<int, int>> res;
    Vertex* cur;
    cur = &vertexes[0];
    int attempts = 0;
    while (n > 3) {
        if (attempts > n) {
            throw invalid_argument("нет ушей");
        }
        Vertex* v2 = cur;
        // v0, v1, v2, v3, v4
        // if v2 is Ear
        // one triangle v0, v1, v3
        // another triangle v1, v3, v4
        if (IsEar(*v2)) {
            Vertex* v1 = v2->prev;
            //Vertex* v0 = v1->prev;
            Vertex* v3 = v2->next;
            //Vertex* v4 = v3->next;
            res.push_back({ v1->vertNum, v3->vertNum });
            v1->next = v3;
            v3->prev = v1;
            if (IsEar(*v1)) v1->isEar = true;
            else v1->isEar = false;

            if (IsEar(*v3)) v3->isEar = true;
            else v3->isEar = false;
            cur = v3;
            n--;
        }
        else {
            cur = cur->next;
        }
        attempts++;
    }
    return res;
}

void Print(vector<pair<int, int>> pairs) {
    ofstream file("result.txt");
    for (const auto& p: pairs)
    {
        file << p.first << ", " << p.second << endl;
    }
    file.close();
}

int main()
{
    Read();
    auto data = Triangulation();
    Print(data);
         
} 

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.


//Начни писать свой triangulate.cpp:
//
//Структура Point{ double x, y; }.
//
//Функция area2(Point a, Point b, Point c) — удвоенная площадь(знак = ориентация).
//
//Функция isEar(...) — проверка, является ли вершина ухом.
//
//Основной цикл : пока вершин > 3, ищем ухо, отрезаем, добавляем треугольник.
//
//
//Для учебного проекта — из текстового файла.Формат простой :
//text
//
//5
//0 0
//1 0
//1 1
//0.5 0.5
//0 1
//
//Первая строка — количество вершин.Дальше — пары x y, по одной на строку, в порядке обхода(по часовой или против — мы определим по знаку площади).
//
//Почему так : ты сам контролируешь формат, не зависишь от библиотек, видишь каждую вершину.Для тестов — создаёшь файлы руками.
//
//использовать индексы(std::vector<int> next, prev) — безопаснее, без утечек.
//
//struct Vertex {
//    Point p;
//    int next;  // индекс в векторе
//    int prev;
//};
//std::vector<Vertex> vertices;