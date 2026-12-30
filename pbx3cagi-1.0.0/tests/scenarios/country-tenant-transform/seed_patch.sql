ALTER TABLE cluster ADD COLUMN serving_country TEXT;
ALTER TABLE cluster ADD COLUMN serving_country_prefixes TEXT;
UPDATE cluster SET countrycode='44', serving_country='GB', serving_country_prefixes='00:0';
UPDATE globals SET emergency='999 112';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match") VALUES ('SoloTrunk','YES','SoloTrunk','Lab trunk','SIP','00:+ 0:+44','');
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('HR','testtn01','+1264 +4470','YES','YES','YES');

ALTER TABLE cluster ADD COLUMN serving_country_transform TEXT;
UPDATE cluster SET serving_country_transform='00:+ 0:+44';
UPDATE trunks SET transform='00:+ 0:+33' WHERE pkey='SoloTrunk';
