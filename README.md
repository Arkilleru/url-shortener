# URL Shortener Service

Сокращатель ссылок на C++20 и [userver](https://github.com/userver-framework/userver).
Ссылки хранятся в памяти процесса. Конкурентный доступ защищён `userver::engine::SharedMutex`.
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

Тесты проверяют создание и редирект, коллизии ID, валидацию URL и blacklist.

## Ручная проверка

После сборки запустите сервис из корня репозитория.

```bash
docker run --rm --cpus 2 -e CPU_LIMIT=2c -p 127.0.0.1:8080:8080 \
  -v "$PWD:/app:ro" -w /app \
  ghcr.io/userver-framework/ubuntu-24.04-userver:latest \
  ./build-debug/url-shortener --config configs/static_config.yaml \
  --config_vars configs/config_vars.yaml
```

В другом терминале создайте ссылку. Для второго запроса подставьте ID из ответа `POST`.

```bash
curl -i -X POST -G --data-urlencode 'url=https://example.com/path?x=1&y=2' \
  http://localhost:8080/v1/shorten
curl -i 'http://localhost:8080/v1/shorten?id=ID'
```

## License

The original template is distributed under the [Apache-2.0 License](https://github.com/userver-framework/userver/blob/develop/LICENSE)
and [CLA](https://github.com/userver-framework/userver/blob/develop/CONTRIBUTING.md). Services based on the template may change
the license and CLA.
