// CG_inC_1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>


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
    if (abs(A.X - B.X) > precision) return (A.X <= Check.X && Check.X <= B.X)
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

    Vertex* curVert = next;
    do {
        Vertex* nextVert = curVert->next;
        if (curVert != prev && nextVert != prev && curVert != next && nextVert != next) {
            if (Intersected(prev->point, next->point, curVert->point, nextVert->point))
                return false;
        }
        curVert = nextVert;
    } while (curVert != next);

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

void EarInit() {
    for (size_t i = 0; i < vertInitNum; i++)
    {
        vertexes[i].isEar = (IsEar(vertexes[i]));
    }
}


// здесь два цикла потому что если мы удалим одно ухо, то соединив v1 с v3,
// v1 может внезапно стать ухом если таковой до этого не была

vector<pair<int, int>> Triangulation() {
    size_t n = vertexes.size();
    vector<pair<int, int>> res;

    EarInit(); 

    Vertex* v2;
    Vertex* head = &vertexes[0];

    //Если подать на вход битый многоугольник (например, самопересекающийся или 
    // с обходом вершин по часовой стрелке), внутренний цикл 
    // do ... while (v2 != head) дойдет до head, выйдет, 
    // но внешний while (n > 3) никогда не остановится, так как n не уменьшилось. 
    // Нужен флаг bool earFound = false; перед do, и если после цикла !earFound,
    // выбрасывать throw runtime_error("Ухо не найдено...").
    bool earFound = false;

    // v0, v1, v2, v3, v4
    // if v2 is Ear
    // one triangle v0, v1, v3
    // another triangle v1, v3, v4
    while (n > 3) {
        v2 = head;
        earFound = false;
        do {
            if (v2->isEar) { 
                earFound = true;
                Vertex* v1 = v2->prev;
                Vertex* v3 = v2->next;

                res.push_back({ v1->vertNum, v3->vertNum });

                v1->next = v3;
                v3->prev = v1;

                // Переклеиваем стикеры ТОЛЬКО двум соседям
                v1->isEar = IsEar(*v1);
                v3->isEar = IsEar(*v3);

                head = v3;
                n--;
                break;
            }
            v2 = v2->next;
        } while (v2 != head);

        if (!earFound) {
            throw runtime_error("Ухо не найдено...");
        }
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
    try
    {
        Read();
        auto data = Triangulation();
        Print(data);
    }
    catch (const std::invalid_argument& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }
         
} 
