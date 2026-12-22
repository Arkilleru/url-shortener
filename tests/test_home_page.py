import pytest


async def test_home_page(service_client):
    response = await service_client.get('/')

    assert response.status == 200
    assert response.headers['Content-Type'].startswith('text/html')
    assert 'Сократить ссылку' in response.text
    assert 'href="/assets/styles.css"' in response.text
    assert 'src="/assets/app.js"' in response.text


@pytest.mark.parametrize(('path', 'content_type'), [
    ('/assets/styles.css', 'text/css'),
    ('/assets/app.js', 'text/javascript'),
])
async def test_page_assets(service_client, path, content_type):
    response = await service_client.get(path)

    assert response.status == 200
    assert response.headers['Content-Type'].startswith(content_type)
    assert response.text
