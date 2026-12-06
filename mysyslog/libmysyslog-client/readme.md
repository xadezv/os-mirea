# libmysyslog-client

`make all` собирает `build/mysyslog-client`, `make deb` — пакет
`libmysyslog-client`, `make clean` удаляет результаты. Нужны GCC и make.
При сборке используется соседний каталог `libmysyslog`.

После установки выберите установленный драйвер, совпадающий с форматом,
и файл, доступный на запись. Пример:

~~~bash
mysyslog-client -m 'Проверка Фисенко' -l INFO -d json -f json -p ./client.jsonl
~~~

Уровни: DEBUG, INFO, WARN, ERROR, CRITICAL. Ключ `-h` выводит справку.
