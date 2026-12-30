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
UPDATE cluster SET abstimeout=0, maxout=1;
UPDATE route SET auth='YES';
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('ALL','testtn01','+33 +1 +44 15 118','YES','YES','YES');


ALTER TABLE ipphone ADD COLUMN abstimeout INTEGER;
UPDATE cluster SET abstimeout=14400,maxout=10;
UPDATE route SET auth='NO';
DELETE FROM cos;

UPDATE ipphone SET abstimeout=0 WHERE shortuid='testex01';
UPDATE cluster SET serving_country=NULL;
