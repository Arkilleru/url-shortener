import pytest

from .http_helpers import assert_redirect, shorten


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
])
async def test_hostname_and_path_allowed(service_client, url):
    short_id = await shorten(service_client, url)
    await assert_redirect(service_client, short_id, url)
