# mysyslog-meta

`make all` оставляет модуль без бинарного файла, `make deb` собирает
метапакет, `make clean` удаляет результаты. Нужны make и dpkg-deb.

После подключения APT-репозитория команда `sudo apt-get install mysyslog-meta`
установит ядро журналирования, оба плагина, клиент и демон.
