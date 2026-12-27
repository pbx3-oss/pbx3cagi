ALTER TABLE cluster ADD COLUMN serving_country TEXT;
ALTER TABLE cluster ADD COLUMN serving_country_prefixes TEXT;
UPDATE cluster SET countrycode='33', serving_country='FR', serving_country_prefixes='00:0';
UPDATE globals SET emergency='15 17 18 112';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match") VALUES ('SoloTrunk','YES','SoloTrunk','Lab trunk','SIP','00:+ 0:+33','');
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('HR','testtn01','+1264 +4470','YES','YES','YES');

ALTER TABLE trunks ADD COLUMN cos_map TEXT; UPDATE trunks SET cos_map='5551234=+33891123456', transform='';
