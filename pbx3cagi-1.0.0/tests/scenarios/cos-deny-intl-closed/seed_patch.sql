INSERT INTO trunks (pkey, active, peername, description, technology, transform) VALUES
    ('Egress', 'YES', 'Egress', 'Lab egress', 'SIP', '00:+ 0:+44');
INSERT INTO cos (pkey, cluster, dialplan, active, orideopen, orideclosed) VALUES
    ('INTL', 'testtn01', 'INTL', 'YES', 'NO', 'NO');
INSERT INTO cos_profile_closed (cluster, profile_pkey, cos_pkey) VALUES
    ('testtn01', 'unrest01', 'INTL');
