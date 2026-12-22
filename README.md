# URL Shortener Service

Сокращатель ссылок на C++20 и [userver](https://github.com/userver-framework/userver).
Ссылки хранятся в PostgreSQL 16. Первичный ключ по короткому ID предотвращает перезапись при конкурентных запросах.
При коллизии префикс SHA-256 удлиняется. Повторная отправка того же URL возвращает прежний ID.

## HTTP API

- `POST /v1/shorten?url=...` возвращает короткую ссылку с кодом `200`. Сервис принимает абсолютные HTTP(S)-адреса длиной до 4096 байт. Некорректный адрес даёт `400`, а домен или поддомен из blacklist даёт `403`. Список проверяется по нормализованному hostname.
- `GET /v1/shorten?id=...` возвращает `302 Found` с исходным URL в `Location`. Для неизвестного ID сервис возвращает `404`.

## Сборка и тесты в Docker

```bash
git clone --branch develop https://github.com/Arkilleru/url-shortener.git
cd url-shortener
make docker-test-debug
```

Тесты поднимают отдельный PostgreSQL и применяют тот же SQL, что и при запуске сервиса. В `tests/` сценарии разделены на редиректы, коллизии, валидацию и blacklist.

## Ручная проверка

После сборки запустите Compose из корня репозитория.

```bash
docker compose up -d
```

Compose ждёт готовности PostgreSQL, применяет `migrations/shortener/001_create_short_links.sql` и запускает приложение на `localhost:8080`. Подключение настраивается через `URL_SHORTENER_DB_DSN`, а данные хранятся в томе `postgres-data`.

Откройте [http://localhost:8080](http://localhost:8080), вставьте URL и нажмите «Сократить». Готовую ссылку можно открыть или скопировать.

Для проверки API через терминал создайте ссылку и подставьте ID из ответа `POST` во второй запрос.

```bash
curl -i -X POST -G --data-urlencode 'url=https://example.com/path?x=1&y=2' \
  http://localhost:8080/v1/shorten
curl -i 'http://localhost:8080/v1/shorten?id=ID'
```

Чтобы проверить сохранность ссылки, перезапустите контейнеры и повторите `GET` с тем же ID.

```bash
docker compose down
docker compose up -d
```

## License

The original template is distributed under the [Apache-2.0 License](https://github.com/userver-framework/userver/blob/develop/LICENSE)
and [CLA](https://github.com/userver-framework/userver/blob/develop/CONTRIBUTING.md). Services based on the template may change
the license and CLA.
