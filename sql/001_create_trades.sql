-- 001: trades table
-- One row per executed trade. Timestamps are stored in UTC (TIMESTAMPTZ).
CREATE TABLE IF NOT EXISTS trades (
    ts      TIMESTAMPTZ    NOT NULL,
    symbol  TEXT           NOT NULL,
    price   NUMERIC(12, 2) NOT NULL,
    size    INTEGER        NOT NULL
);