ALTER TABLE cluster ADD COLUMN serving_country TEXT;
ALTER TABLE cluster ADD COLUMN serving_country_prefixes TEXT;
UPDATE cluster SET countrycode='1', serving_country='US', serving_country_prefixes='011:1';
UPDATE globals SET emergency='911';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match") VALUES ('SoloTrunk','YES','SoloTrunk','Lab trunk','SIP','011:+ 1:+1 2:+12 3:+13 4:+14 5:+15 6:+16 7:+17 8:+18 9:+19','');
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('HR','testtn01','+1876 +1252','YES','YES','YES');



ALTER TABLE cluster ADD COLUMN allowed_numbers TEXT;
UPDATE cluster SET allowed_numbers='' WHERE shortuid='testtn01';
INSERT INTO cluster (shortuid,pkey,allowed_numbers) SELECT 'othertn1','othertn1','+18765550100';
