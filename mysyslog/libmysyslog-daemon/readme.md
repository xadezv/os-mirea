# libmysyslog-daemon

`make all` собирает `build/mysyslog-daemon`, `make deb` — пакет
`libmysyslog-daemon`, `make clean` удаляет результаты. Нужны GCC и make.
При сборке используется соседний каталог `libmysyslog`.

Пакет устанавливает службу `mysyslog-daemon.service` с запуском при загрузке.
В `/etc/mysyslog/mysyslog.cfg` задаются абсолютный `path`, `driver` и
`format`. Драйвер и формат должны совпасть. По умолчанию выбран текстовый
драйвер и каталог журналов службы `/var/log/mysyslog/`. Для JSON нужен
`libmysyslog-json`.

~~~bash
sudo systemctl start mysyslog-daemon
sudo systemctl reload mysyslog-daemon
sudo systemctl status mysyslog-daemon
sudo systemctl stop mysyslog-daemon
~~~

Демон перебирает пять уровней по кругу с интервалом две секунды.
SIGHUP перечитывает конфигурацию, SIGINT и SIGTERM завершают работу
с записью о завершении. Если новая конфигурация неверна или новый
журнал нельзя открыть, демон продолжает писать по прежней конфигурации.
