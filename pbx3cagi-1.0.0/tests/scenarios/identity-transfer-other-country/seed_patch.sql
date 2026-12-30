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
INSERT INTO cluster (id,shortuid,pkey,countrycode,serving_country,serving_country_prefixes,clusterclid)
VALUES ('second','testtn02','tenant02','353','IE','00:0','+35315550100');
INSERT INTO ipphone (id,shortuid,pkey,cluster,callerid,dvrvmail) VALUES ('secondphone','testex03','1201','testtn02','+35315550101','1201');
INSERT INTO route VALUES ('R2','testtn02','YES','_0XXX. _00XX.','NO','SoloTrunk','None','None','None','','');

UPDATE ipphone SET callerid='015550101' WHERE shortuid='testex03';
