# libmysyslog

`make all` собирает `build/libmysyslog.so.1`, `make deb` — пакет
`libmysyslog`, `make clean` удаляет результаты сборки. Нужны GCC, glibc и make.

Подключите `mysyslog.h`, скомпонуйте программу с `-lmysyslog` и вызовите
`mysyslog(msg, level, driver, format, path)`. Константы для пяти уровней
и двух форматов находятся в заголовке. Результат — 0 при записи и −1 при
ошибке с установленным `errno`. Поток открывается в режиме добавления,
а блокировка `flock` защищает запись при одновременных вызовах. Модуль
загружает драйвер через `dlopen`, находит `mysyslog_write_record` через
`dlsym` и освобождает дескриптор через `dlclose`.
