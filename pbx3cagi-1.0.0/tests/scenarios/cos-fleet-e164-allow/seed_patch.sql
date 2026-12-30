UPDATE cluster SET countrycode='44';
INSERT INTO trunks (pkey,active,peername,description,technology,transform,"match") VALUES ('Egress','YES','Egress','Lab trunk','SIP','','');
INSERT INTO cos (pkey,cluster,dialplan,active,orideopen,orideclosed) VALUES ('HR','testtn01','+1264 +4470','YES','YES','YES');
