UPDATE cluster SET callrecord_1 = 'Inbound' WHERE shortuid = 'testtn01';
CREATE TABLE IF NOT EXISTS queue (
    "id" TEXT PRIMARY KEY,
    "shortuid" TEXT UNIQUE,
    "pkey" TEXT NOT NULL,
    "cluster" TEXT,
    "devicerec" TEXT,
    UNIQUE("cluster", "pkey")
);
INSERT INTO queue (id, shortuid, pkey, cluster, devicerec) VALUES
    ('fix00000000000000000000042', 'qtest03', '1000', 'testtn01', 'default');
