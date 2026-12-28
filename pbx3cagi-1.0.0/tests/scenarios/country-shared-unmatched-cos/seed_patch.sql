ALTER TABLE cluster ADD COLUMN serving_country TEXT;
ALTER TABLE cluster ADD COLUMN serving_country_prefixes TEXT;
UPDATE cluster SET countrycode='1', serving_country='US', serving_country_prefixes='011:1';
UPDATE globals SET emergency='911';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match") VALUES ('SoloTrunk','YES','SoloTrunk','Lab trunk','SIP','011:+ 1:+1 2:+12 3:+13 4:+14 5:+15 6:+16 7:+17 8:+18 9:+19','');
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('HR','testtn01','+1264 +4470','YES','YES','YES');


UPDATE trunks SET transform='00:+ 0:+44';
INSERT INTO cluster(id,shortuid,pkey,cname,active,countrycode,serving_country,serving_country_prefixes)
VALUES ('other','testtn02','testtn02','Other','YES','44','GB','00:0');

INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('BLOCK','testtn01','+1513','YES','YES','YES');
