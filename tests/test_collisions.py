import asyncio

from .http_helpers import assert_redirect, shorten


async def test_shorten_collision(service_client):
    first_url = 'https://example.com/4619'
    second_url = 'https://example.com/5078'

    first_id = await shorten(service_client, first_url)
    second_id = await shorten(service_client, second_url)

    assert first_id == '5c9d70'
    assert second_id == '5c9d705a'
    assert await shorten(service_client, first_url) == first_id
    assert await shorten(service_client, second_url) == second_id

    await assert_redirect(service_client, first_id, first_url)
    await assert_redirect(service_client, second_id, second_url)


async def test_concurrent_posts(service_client):
    urls = ('https://example.com/4619', 'https://example.com/5078')
    ids = await asyncio.gather(
        *(shorten(service_client, url) for url in urls * 4),
    )

    assert ids[::2] == [ids[0]] * 4
    assert ids[1::2] == [ids[1]] * 4
    assert ids[0] != ids[1]
    await assert_redirect(service_client, ids[0], urls[0])
    await assert_redirect(service_client, ids[1], urls[1])
