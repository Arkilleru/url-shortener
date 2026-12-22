import pytest

from .http_helpers import assert_redirect, shorten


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
    'HTTPS://example.com/',
    'http://[2001:db8::1]:8080/',
    'https://xn--e1afmkfd.xn--p1ai/',
])
async def test_valid_url(service_client, url):
    short_id = await shorten(service_client, url)
    await assert_redirect(service_client, short_id, url)
