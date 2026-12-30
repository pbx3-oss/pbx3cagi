UPDATE cluster SET callrecord_1 = 'None' WHERE shortuid = 'testtn01';
UPDATE ipphone SET devicerec = 'Outbound' WHERE pkey = '1101' AND cluster = 'testtn01';
INSERT INTO trunks (pkey, active, peername, description, technology, transform) VALUES
    ('Egress', 'YES', 'Egress', 'Lab egress', 'SIP', '00:+ 0:+44');
