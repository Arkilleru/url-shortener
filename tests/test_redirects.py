from .http_helpers import assert_redirect, shorten


async def test_shorten_and_redirect(service_client):
    url = 'https://google.com'
    short_id = await shorten(service_client, url)
    await assert_redirect(service_client, short_id, url)


async def test_unknown_id(service_client):
    response = await service_client.get(
        '/v1/shorten',
        params={'id': 'unknown'},
        allow_redirects=False,
    )
    assert response.status == 404
