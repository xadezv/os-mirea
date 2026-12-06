# libmysyslog-json

`make all` компилирует `libmysyslog-json.so`, `make deb` собирает его
отдельный пакет, `make clean` удаляет результаты. Нужны GCC, make и
`libjson-c-dev`. В Astra SE 1.7.6 пакет зависит от `libjson-c3`.

Установите пакет вместе с `libmysyslog`. Выберите драйвер и формат `json`.
Каждый вызов дописывает отдельный объект JSON с полями `timestamp`,
`log_level`, `process` и `message`. Сериализацию и экранирование выполняет
json-c. Файл можно разбирать построчно.
