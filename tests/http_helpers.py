async def shorten(service_client, url):
    response = await service_client.post('/v1/shorten', params={'url': url})

    assert response.status == 200
    _, _, short_id = response.text.strip().partition('id=')
    assert short_id
    return short_id


async def assert_redirect(service_client, short_id, url):
    redirect = await service_client.get(
        '/v1/shorten',
        params={'id': short_id},
        allow_redirects=False,
    )

    assert redirect.status == 302
    assert redirect.headers['Location'] == url
