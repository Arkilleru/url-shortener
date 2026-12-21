import pytest


async def _shorten(service_client, url):
    response = await service_client.post('/v1/shorten', params={'url': url})

    assert response.status == 200
    _, _, short_id = response.text.strip().partition('id=')
    assert short_id
    return short_id


async def _assert_redirect(service_client, short_id, url):
    redirect = await service_client.get(
        '/v1/shorten',
        params={'id': short_id},
        allow_redirects=False,
    )

    assert redirect.status == 302
    assert redirect.headers['Location'] == url


async def test_shorten_and_redirect(service_client):
    url = 'https://google.com'
    short_id = await _shorten(service_client, url)
    await _assert_redirect(service_client, short_id, url)


async def test_shorten_collision(service_client):
    first_url = 'https://example.com/4619'
    second_url = 'https://example.com/5078'

    first_id = await _shorten(service_client, first_url)
    second_id = await _shorten(service_client, second_url)

    assert first_id == '5c9d70'
    assert second_id == '5c9d705a'
    assert await _shorten(service_client, first_url) == first_id
    assert await _shorten(service_client, second_url) == second_id

    await _assert_redirect(service_client, first_id, first_url)
    await _assert_redirect(service_client, second_id, second_url)


@pytest.mark.parametrize('url', [
    '',
    '/relative',
    'https://',
    'https:/example.com/',
    'https:///example.com/',
    'ftp://example.com/',
    'https://example.com:99999/',
    'https://example.com:80junk/',
    'https://[example.com]/',
    'https://user@example.com/',
    'https://example.com/with space',
    'https://example.com/with\x00null',
    'https://пример.рф/',
    pytest.param('https://example.com/' + 'a' * 4096, id='too-long'),
])
async def test_invalid_url(service_client, url):
    response = await service_client.post(
        '/v1/shorten',
        params={'url': url},
    )

    assert response.status == 400


@pytest.mark.parametrize('url', [
    'http://malware.ru/danger',
    'https://bit.ly/',
    'https://sub.bit.ly/',
    'https://SUB.BIT.LY.:8443/',
    'https://sub.bit%2Ely/',
])
async def test_blacklist(service_client, url):
    response = await service_client.post(
        '/v1/shorten',
        params={'url': url},
    )

    assert response.status == 403
    assert 'blacklisted' in response.text


@pytest.mark.parametrize('url', [
    'https://notbit.ly/',
    'https://bit.ly.example.com/',
    'http://example.com/articles/bit.ly?source=t.co',
    'HTTPS://example.com/',
    'http://[2001:db8::1]:8080/',
    'https://xn--e1afmkfd.xn--p1ai/',
])
async def test_allowed_url(service_client, url):
    short_id = await _shorten(service_client, url)
    await _assert_redirect(service_client, short_id, url)
