# Turtle Grand Prix

Простой графический проект на C++, реализующий гонку черепах с помощью SFML.

## О проекте

В проекте один файл: `turtle_race.cpp`.
Это приложение рисует трассу и двух черепах, которые движутся к финишу с переменной скоростью и выносливостью.

## Библиотеки и зависимости

Для сборки требуется:

- `SFML` (Simple and Fast Multimedia Library)
- Стандартная библиотека C++

На Linux обычно устанавливается пакет:

- `libsfml-dev`

Если используете Debian/Ubuntu:

```bash
sudo apt update
sudo apt install libsfml-dev
```

## Сборка

В каталоге проекта выполните команду:

```bash
g++ turtle_race.cpp -o turtle_race -std=c++17 $(pkg-config --cflags --libs sfml-graphics sfml-window sfml-system)
```

Если `pkg-config` не установлен, добавьте:

```bash
sudo apt install pkg-config
```

## Запуск

После сборки запустите:

```bash
./turtle_race
```

Если приложение не показывает текст на экране, возможно, не найден системный шрифт. В коде ищутся следующие пути:

- `/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf`
- `/usr/share/fonts/truetype/freefont/FreeSans.ttf`
- `/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf`

Если эти файлы отсутствуют, приложение все равно запустится, но подписи могут не отображаться.

## Примечания

- Проект не требует дополнительных ресурсов или графических файлов.
- Если хотите изменить скорость или цвета, можно редактировать параметры в массиве `turtles`.
- Программа работает в окне `1100x620` пикселей с частотой кадров до `60 FPS`.
