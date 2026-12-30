ALTER TABLE cluster ADD COLUMN serving_country TEXT;
ALTER TABLE cluster ADD COLUMN serving_country_prefixes TEXT;
ALTER TABLE cluster ADD COLUMN localarea TEXT;
ALTER TABLE cluster ADD COLUMN localdplan TEXT;
ALTER TABLE trunks ADD COLUMN callerid TEXT;
UPDATE cluster SET countrycode='44', serving_country='GB', serving_country_prefixes='00:0', clusterclid='+442079460100', localarea='01924', localdplan='_9XXXXX';
UPDATE globals SET emergency='999 112';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match",callerid) VALUES ('SoloTrunk','YES','SoloTrunk','Lab trunk','SIP','00:+ 0:+44','','+442079460199');
CREATE TABLE route (pkey TEXT, cluster TEXT, active TEXT, dialplan TEXT, auth TEXT, path1 TEXT, path2 TEXT, path3 TEXT, path4 TEXT, alternate TEXT, strategy TEXT);
INSERT INTO route VALUES ('R1','testtn01','YES','_0XXX. _00XX.','NO','SoloTrunk','None','None','None','','');
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('HR','testtn01','+1264 +4470','YES','YES','YES');
INSERT INTO cos_profile (pkey,cluster,is_default) VALUES ('restricted','testtn01','NO');
INSERT INTO cos (pkey,cluster,dialplan,active) VALUES ('BLOCKNAT','testtn01','+4420','YES');
INSERT INTO cos_profile_open (cluster,profile_pkey,cos_pkey) VALUES ('testtn01','restricted','BLOCKNAT');

UPDATE cluster SET clusterclid='02079460100' WHERE shortuid='testtn01';
UPDATE ipphone SET callerid='' WHERE shortuid IN ('testex01','testex02');



ALTER TABLE trunks ADD COLUMN send_pai TEXT;
ALTER TABLE trunks ADD COLUMN identity_policy TEXT;
UPDATE trunks SET send_pai='YES' WHERE pkey='SoloTrunk';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match",callerid,send_pai,identity_policy)
VALUES ('OtherTrunk','YES','OtherTrunk','Other carrier','SIP','00:+ 0:+44','','+442079460188','YES','cross_from=pbx;cross_pai=original');
UPDATE route SET path1='OtherTrunk' WHERE pkey='R1';
