UPDATE cluster SET callrecord_1 = 'None' WHERE shortuid = 'testtn01';
CREATE TABLE IF NOT EXISTS queue (
    "id" TEXT PRIMARY KEY,
    "shortuid" TEXT UNIQUE,
    "pkey" TEXT NOT NULL,
    "cluster" TEXT,
    "devicerec" TEXT,
    UNIQUE("cluster", "pkey")
);
INSERT INTO queue (id, shortuid, pkey, cluster, devicerec) VALUES
    ('fix00000000000000000000043', 'qtest04', '1000', 'testtn01', 'Inbound');
