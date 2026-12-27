UPDATE cluster SET countrycode='44';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match") VALUES ('SoloTrunk','YES','SoloTrunk','Lab trunk','SIP','','');
ALTER TABLE trunks ADD COLUMN cos_map TEXT;
UPDATE trunks SET cos_map='101';
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('HR','testtn01','+1264 +4470','YES','YES','YES');
