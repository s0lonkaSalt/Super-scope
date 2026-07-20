
#include <iostream>
#include <Windows.h>
#include <Magnification.h> // Библиотека для работы с масштабом
#pragma comment(lib, "Magnification.lib") // Путь к библиотеке

#include "config.h"


using namespace std;



int main()
{
    // Установка русской локали
    setlocale(LC_ALL, "Russian");
    // Чтобы консоль поддерживала UTF-8
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);


    Config config;

    if (!config.Load("config.json")) {
        cout << "Не удалось загрузить конфигурационный файл!" << endl;
        return 1;
    }


    float zoom = config.zoom2_0x;
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);


    bool scope_on = false;
    MagInitialize(); // инициализация библиотеки
    

    while (1)
    {
        // если клавиша esc - ВЫХОД
        //if (GetAsyncKeyState(VK_NUMPAD0) & 0x8000) {
        //    MagSetFullscreenTransform(1.0f, 0, 0);
        //    exit(0);
        //}

        // При Caps lock меняем вкл/выкл прицел
        if (GetAsyncKeyState(config.Htoggle.keys[0])) {
            if (scope_on)  cout << "Прицел (OFF) выключен!\n"; 
            else           cout << "Прицел (ON)  включен!\n";
            scope_on = !scope_on; 
            
        }

        // Смена режимов прицеливания
        if      (GetAsyncKeyState(VK_F5)) { zoom = config.zoom1_5x; cout << "zoom = 1.5\n";}
        else if (GetAsyncKeyState(VK_F6)) { zoom = config.zoom2_0x; cout << "zoom = 2.0\n";}
        else if (GetAsyncKeyState(VK_F7)) { zoom = config.zoom3_0x; cout << "zoom = 3.0\n";}
        else if (GetAsyncKeyState(VK_F8)) { zoom = config.zoom4_0x; cout << "zoom = 4.0\n"; }
        Sleep(100);

        // Координаты центра
        float offsetX = (screenWidth - screenWidth / zoom) / 2.0f;
        float offsetY = (screenHeight - screenHeight / zoom) / 2.0f;

        // Основное условие для увеличения окна (Зажата правая кнопка мыши и включён прицел)
        if ((GetAsyncKeyState(config.Huse.keys[0]) & 0x8000) && scope_on) {
            MagSetFullscreenTransform(zoom, offsetX, offsetY); // увеличиваем масштаб
        }
        else {
            MagSetFullscreenTransform(1.0f, 0, 0);
        }

        // Уменьшение нагрузки
        Sleep(50);
    }

    MagSetFullscreenTransform(1.0f, 0, 0);
    return 0;
}