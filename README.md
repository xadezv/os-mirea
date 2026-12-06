# Практическое задание на лекции по ОС

Фисенко Дмитрий Анатольевич, ККСО-23-25. Стенд — Astra Linux Special Edition 1.7.6.

## Задание 1. Сведения о системе

Утилита использует Bash, GNU getopt из util-linux, getent, coreutils и procps.
Она выводит в первой колонке имя пользователя, во второй — домашний каталог.
Процессы выводятся в порядке возрастания PID.

```bash
./fisenko-system.sh -u
./fisenko-system.sh --processes
./fisenko-system.sh -up -l 'system output.log' -e errors.log
./fisenko-system.sh --help
./fisenko-system.sh --users --log missing/users.log --errors errors.log
```

`-u` и `-p` работают вместе. Справка имеет приоритет над обеими выборками.
`-l` и `-e` создают или перезаписывают файлы. Родительские каталоги должны
существовать, а файлы для двух потоков должны различаться. Диагностика getopt
и ошибки открытия файла stderr остаются в исходном stderr. После открытия
файла stderr туда же попадают ошибки доступа к файлу stdout и stderr
запущенных команд. Успех возвращает 0, ошибка выполнения — 1, ошибка
аргументов — 2.

## Задание 2. Журналирование mysyslog

| Подпроект | Назначение |
|---|---|
| [libmysyslog](mysyslog/libmysyslog/readme.md) | API и динамическая загрузка |
| [libmysyslog-text](mysyslog/libmysyslog-text/readme.md) | Текстовый плагин |
| [libmysyslog-json](mysyslog/libmysyslog-json/readme.md) | Плагин JSON Lines |
| [libmysyslog-client](mysyslog/libmysyslog-client/readme.md) | Запись из командной строки |
| [libmysyslog-daemon](mysyslog/libmysyslog-daemon/readme.md) | Служба systemd |
| [mysyslog-meta](mysyslog/mysyslog-meta/readme.md) | Установка всех модулей |

Для сборки на Astra SE 1.7.6 нужны GCC, libc6-dev, make, libjson-c-dev,
dpkg и apt-utils. Для подписания используется GnuPG.

~~~bash
cd mysyslog
make all
make deb
make -C libmysyslog-json deb
make repo SIGN_KEY="$FISENKO_SIGN_KEY"
gpg --export "$FISENKO_SIGN_KEY" > fisenko.gpg
~~~

`FISENKO_SIGN_KEY` содержит отпечаток ключа подписи. Каталог
`build/repo` содержит DEB, индекс и подписанный `InRelease`.
На сервере его можно раздавать по HTTP. Команда стенда:

~~~bash
python3 -m http.server 8028 --bind 10.28.12.10 --directory build/repo
~~~

На клиенте установите публичный ключ, предварительно сверив его отпечаток.
Затем подключите плоский репозиторий и установите метапакет:

~~~bash
sudo install -m 644 fisenko.gpg /usr/share/keyrings/fisenko-mysyslog.gpg
sudo tee /etc/apt/sources.list.d/fisenko-mysyslog.list <<'APT'
deb [signed-by=/usr/share/keyrings/fisenko-mysyslog.gpg] http://10.28.12.10:8028/ ./
APT
sudo apt-get update
sudo apt-get install mysyslog-meta
mysyslog-client -m 'Фисенко, ККСО-23-25' -l INFO -d text -f text -p ./fisenko.log
sudo systemctl status mysyslog-daemon
~~~

`make clean` удаляет результаты сборки и сгенерированный репозиторий.
