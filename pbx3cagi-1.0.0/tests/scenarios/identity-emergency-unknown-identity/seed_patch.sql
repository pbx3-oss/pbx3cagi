ALTER TABLE cluster ADD COLUMN serving_country TEXT;
ALTER TABLE cluster ADD COLUMN serving_country_prefixes TEXT;
ALTER TABLE cluster ADD COLUMN emergency TEXT;
ALTER TABLE trunks ADD COLUMN cos_map TEXT;
ALTER TABLE trunks ADD COLUMN cluster TEXT;
UPDATE cluster SET countrycode='33', serving_country='FR', serving_country_prefixes='00:0', emergency='15 17 18 112', clusterclid='+33142685300';
UPDATE globals SET emergency='999 112 911';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match",cos_map,cluster) VALUES
 ('SimA','YES','SimA','Simulated carrier A','SIP','00:+ 0:+33','','118 36','testtn01'),
 ('SimB','YES','SimB','Simulated carrier B','SIP','00:+ 0:+33','','','testtn01'),
 ('Other','YES','Other','Other tenant carrier','SIP','','','','testtn02'),
 ('Egress','NO','Egress','Simulated fleet edge','SIP','00:+ 0:+33','','118','testtn01');
CREATE TABLE route (pkey TEXT, cluster TEXT, active TEXT, dialplan TEXT, auth TEXT, path1 TEXT, path2 TEXT, path3 TEXT, path4 TEXT, alternate TEXT, strategy TEXT);
INSERT INTO route VALUES ('MainOut','testtn01','YES','_0XXX. _00XX.','NO','SimA','SimB','None','None','','');
INSERT INTO cluster(id,pkey,shortuid,countrycode,serving_country,serving_country_prefixes,emergency) VALUES ('t2','tenant02','testtn02','44','GB','00:0','999 112');

UPDATE cluster SET clusterclid='123456789012345678' WHERE shortuid='testtn01';
