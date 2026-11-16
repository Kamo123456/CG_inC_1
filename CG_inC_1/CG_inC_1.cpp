// CG_inC_1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

using namespace std;

double precision = 0.00001;

struct Point {
    int X;
    int Y;
};

struct Vertex {
    int vertNum;
    Point point;
    bool isEar;
    int prev;
    int next;
};


vector<Vertex> vertexes;


int Left(Point A, Point B, Point C) {
    Point vectorAB;
    Point vectorAC;
    vectorAB.X = B.X - A.X;
    vectorAB.Y = B.Y - A.Y;
    vectorAC.X = C.X - A.X;
    vectorAC.Y = C.Y - A.Y;
    double vectProd = vectorAB.X * vectorAC.Y - vectorAB.Y * vectorAC.X;
    return vectProd > precision ? 1 : (vectProd < -precision ? -1 : 0);
}

bool InCone(Point a, Point b, Point a1, Point a2) {
    int ALR1 = Left(a, b, a1);
    int ALR2 = Left(a, b, a2);
    return ALR1 * ALR2 == -1;
}

void Read(){
    
    ifstream file("polyline.txt");
    if (file.is_open()) {
        int n;
        double x, y;
        while (file>>n>>x>>y)
        {
            Vertex vert;
            vert.vertNum = n;
            vert.point = Point(x, y);
            vert.isEar = false;
            vertexes.push_back(vert);
        }
        n = vertexes.size();
        if (n==1){
            vertexes[0].prev = vertexes[0].vertNum;
            vertexes[0].next = vertexes[0].vertNum;
        }
        else
        {
            for (size_t i = 0; i < n; i++)
            {
                if (i == 0) {
                    vertexes[i].prev = vertexes[n - 1].vertNum;
                    vertexes[i].next = vertexes[i+1].vertNum;
                }
                else if (i == n - 1) {
                    vertexes[i].prev = vertexes[n - 1].vertNum;
                    vertexes[i].next = vertexes[0].vertNum;
                }
                else {
                    vertexes[i].prev = vertexes[i - 1].vertNum;
                    vertexes[i].next = vertexes[i + 1].vertNum;
                }
            }
        }
    }
}

void definition() {

}

int main()
{
    cout << "Hello World!\n";
    // check1
         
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