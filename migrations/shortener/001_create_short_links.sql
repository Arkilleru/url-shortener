CREATE TABLE IF NOT EXISTS public.short_links (
    short_id text PRIMARY KEY,
    target_url text NOT NULL
);
