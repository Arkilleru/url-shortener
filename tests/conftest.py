import pytest
from testsuite.databases.pgsql import discover

pytest_plugins = ['pytest_userver.plugins.postgresql']


@pytest.fixture(scope='session')
def pgsql_local(service_source_dir, pgsql_local_create):
    migrations = service_source_dir / 'migrations'
    databases = discover.find_schemas(None, [migrations])
    return pgsql_local_create(list(databases.values()))


@pytest.fixture(autouse=True)
def prepare_database(pgsql):
    """Apply the PostgreSQL fixture and isolate database contents per test."""
