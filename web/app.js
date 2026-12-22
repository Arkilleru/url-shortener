const form = document.querySelector('#shorten-form');
const input = document.querySelector('#long-url');
const submit = document.querySelector('#shorten-button');
const error = document.querySelector('#form-error');
const result = document.querySelector('#result');
const link = document.querySelector('#short-link');
const copy = document.querySelector('#copy-button');
const status = document.querySelector('#status');
const requestError = 'Не удалось сократить ссылку. Попробуйте ещё раз.';

input.addEventListener('input', () => {
  error.textContent = '';
  input.removeAttribute('aria-invalid');
});

form.addEventListener('submit', async (event) => {
  event.preventDefault();
  if (submit.disabled) return;

  error.textContent = '';
  status.textContent = '';
  result.hidden = true;
  input.removeAttribute('aria-invalid');

  const url = input.value.trim();
  if (!url) {
    error.textContent = 'Вставьте ссылку.';
    input.setAttribute('aria-invalid', 'true');
    input.focus();
    return;
  }

  submit.disabled = true;
  submit.textContent = 'Сокращаем…';

  try {
    const endpoint = new URL(form.action);
    endpoint.searchParams.set('url', url);
    const response = await fetch(endpoint, {method: 'POST'});
    if (!response.ok) {
      if (response.status === 400 || response.status === 403) {
        input.setAttribute('aria-invalid', 'true');
        error.textContent = response.status === 403
          ? 'Этот домен заблокирован.'
          : 'Проверьте ссылку. Нужен полный адрес с http:// или https://.';
      } else {
        error.textContent = requestError;
      }
      return;
    }

    const body = await response.text();
    const match = body.match(/[?&]id=([0-9a-f]{6,64})\s*$/);
    if (!match) throw new Error('Missing short ID');

    const shortUrl = new URL(endpoint.pathname, endpoint.origin);
    shortUrl.searchParams.set('id', match[1]);
    link.href = shortUrl.href;
    link.textContent = shortUrl.href;
    result.hidden = false;
    status.textContent = 'Ссылка готова.';
  } catch {
    error.textContent = requestError;
  } finally {
    submit.disabled = false;
    submit.textContent = 'Сократить';
  }
});

copy.addEventListener('click', async () => {
  const shortUrl = link.href;
  try {
    await navigator.clipboard.writeText(shortUrl);
    if (!result.hidden && link.href === shortUrl) {
      status.textContent = 'Ссылка скопирована.';
    }
  } catch {
    if (result.hidden || link.href !== shortUrl) return;
    const selection = window.getSelection();
    const range = document.createRange();
    range.selectNodeContents(link);
    selection.removeAllRanges();
    selection.addRange(range);
    status.textContent = 'Скопируйте выделенную ссылку вручную.';
  }
});
