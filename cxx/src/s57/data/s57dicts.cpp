/// \file s57dicts.cpp
/// \brief HydrOffice S57 dicts
/// \author: gmasetti@ccom.unh.edu
 
#include "s57/data/s57dicts.h"


namespace hyo {

	// RNCM

	std::map<uint8_t, std::string> S57Dicts::init_RCNMs()
	{
		std::map<uint8_t, std::string> RCNMs;

		RCNMs[10] = "Data Set Identification";
		RCNMs[20] = "Data Set Geographic Reference";
		RCNMs[30] = "Data Set History";
		RCNMs[40] = "Data Set Accuracy";
		RCNMs[50] = "Catalogue Directory";
		RCNMs[60] = "Catalogue Cross Reference";
		RCNMs[70] = "Data Dictionary Definition";
		RCNMs[80] = "Data Dictionary Domain";
		RCNMs[90] = "Data Dictionary Schema";
		RCNMs[100] = "Feature";
		RCNMs[110] = "Isolated Node";
		RCNMs[120] = "Connected Node";
		RCNMs[130] = "Edge";
		RCNMs[140] = "Face";

		return RCNMs;
	}

	const std::map<uint8_t, std::string> S57Dicts::RCNMs = S57Dicts::init_RCNMs();

	bool S57Dicts::is_valid_RCNM( uint8_t value)
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::RCNMs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::RCNMs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// EXPP

	std::map<uint8_t, std::string> S57Dicts::init_EXPPs()
	{
		std::map<uint8_t, std::string> EXPPs;

		EXPPs[1] = "Data set is new";
		EXPPs[2] = "Data set is a revision to an existing one";

		return EXPPs;
	}

	std::map<uint8_t, std::string> const S57Dicts::EXPPs = S57Dicts::init_EXPPs();

	bool S57Dicts::is_valid_EXPP( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::EXPPs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::EXPPs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// STED

	std::map<std::string, double> S57Dicts::init_STEDs()
	{
		std::map<std::string, double> STEDs;

		STEDs["03.1"] = 3.1;

		return STEDs;
	}

	std::map<std::string, double> const S57Dicts::STEDs = S57Dicts::init_STEDs();

	bool S57Dicts::is_valid_STED( std::string value )
	{
		std::map<std::string, double>::const_iterator it_begin = S57Dicts::STEDs.begin();
		std::map<std::string, double>::const_iterator it_end = S57Dicts::STEDs.end();
		for(std::map<std::string, double>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}


	// PRSP

	std::map<uint8_t, std::string> S57Dicts::init_PRSPs()
	{
		std::map<uint8_t, std::string> PRSPs;

		PRSPs[1] = "Electronic Navigational Chart";
		PRSPs[2] = "IHO Object Catalogue Data Dictionary";

		return PRSPs;
	}

	std::map<uint8_t, std::string> const S57Dicts::PRSPs = S57Dicts::init_PRSPs();

	bool S57Dicts::is_valid_PRSP( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::PRSPs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::PRSPs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// PROF

	std::map<uint8_t, std::string> S57Dicts::init_PROFs()
	{
		std::map<uint8_t, std::string> PROFs;

		PROFs[1] = "ENC New";
		PROFs[2] = "ENC Revision";
		PROFs[3] = "IHO Data Dictionary";

		return PROFs;
	}

	std::map<uint8_t, std::string> const S57Dicts::PROFs = S57Dicts::init_PROFs();

	bool S57Dicts::is_valid_PROF( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::PROFs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::PROFs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// AGEN

	std::map<uint16_t, std::string> S57Dicts::init_AGENs()
	{
		std::map<uint16_t, std::string> AGENs;

		// based on S-62 31 July 2026

		AGENs[0] = "UKHO test and sample datasets";
		AGENs[1] = "Servicio de Hidrografia Naval, Argentina";
		AGENs[10] = "Hydrographic Service, Royal Australian Navy, Australia";
		AGENs[11] = "Australian Hydrographic Office - Defence forces";
		AGENs[20] = "Hydrographic Section, Survey Directorate, Bahrain";
		AGENs[30] = "Antwerpse Zeediensten Hydrografie, Belgium";
		AGENs[40] = "Diretoria de Hidrografia e Navegacao, Brazil";
		AGENs[50] = "Canadian Hydrographic Service, Canada";
		AGENs[51] = "Canadian Forces";
		AGENs[60] = "Servicio Hidrogr fico y Oceanografico de la Armada, Chile";
		AGENs[70] = "Maritime Safety Administration, China";
		AGENs[71] = "Navigation Guarantee Department, China";
		AGENs[72] = "Hong Kong Hydrographic Service";
		AGENs[73] = "Macau Special Administrative Region";
		AGENs[80] = "Drzavni Hidrografski Institut, Croatia";
		AGENs[90] = "Instituto Cubano de Hidrografia, Cuba";
		AGENs[100] = "Department of Lands &amp; Surveys, Hydrographic Unit, Cyprus";
		AGENs[110] = "Kort-Og Matrikelstyrelsen, Denmark";
		AGENs[111] = "Farvandsvaesenet, Denmark";
		AGENs[112] = "Umhvørvisstovan (Faroe Islands)";
		AGENs[120] = "Departamento Hidrografico, Marina de Guerra, Dominican Rep.";
		AGENs[130] = "Instituto Oceanografico de la Armada, Ecuador";
		AGENs[140] = "Shobat al Misaha al Baharia, Egypt";
		AGENs[150] = "Fiji Hydrographic Service, Fiji";
		AGENs[160] = "Merenkulkuhallitus, Merikarttaosasto, Finland";
		AGENs[170] = "Service Hydrographique et Oceanographique de la Marine, France";
		AGENs[180] = "Bundesamt fuer Seeschiffahrt und Hydrographie, Germany";
		AGENs[190] = "Hellenic Navy Hydrographic Service, Greece";
		AGENs[200] = "Departamento de Sistemas Hidraulicos, Guatemala";
		AGENs[201] = "Instituto Geogr fico Militar, Guatemala";
		AGENs[210] = "Sjomaelingar Islands, Iceland";
		AGENs[220] = "Naval Hydrographic Office, India";
		AGENs[221] = "Indian Navy Specific";
		AGENs[222] = "Inland Waterway Authority of India";
		AGENs[230] = "Dinas Hidro-Oseanografi (Dishidros), Indonesia";
		AGENs[240] = "Ports and Shipping Organization, Iran";
		AGENs[250] = "Istituto Idrografico della Marina, Italy";
		AGENs[260] = "Japan Hydrographic Department, Japan";
		AGENs[270] = "Hydrographic Department of the DPRK, Korea (DPR of)";
		AGENs[280] = "Office of Hydrographic Affairs, Korea (Rep. of)";
		AGENs[290] = "Royal Malaysian Navy Hydrographic Department, Malaysia";
		AGENs[300] = "Departement des Travaux Publics et des Affaires Sociales, Monaco";
		AGENs[310] = "Dienst der Hydrografie Koninklijke Marine, Netherlands";
		AGENs[320] = "Royal New Zealand Navy Hydrographic Office, New Zealand";
		AGENs[321] = "Geospatial Intelligence New Zealand";
		AGENs[330] = "Nigerian Navy Hydrographic Office, Nigeria";
		AGENs[340] = "Norwegian Hydrographic Service, Norway";
		AGENs[341] = "Electronic Chart Centre, Norway";
		AGENs[342] = "Norwegian Defence";
		AGENs[350] = "National Hydrographic Organization, Oman";
		AGENs[360] = "Pakistan Hydrographic Department, Pakistan";
		AGENs[370] = "Department of Transport, Maritime Division, Papua New Guinea";
		AGENs[380] = "Direccion de Hidrografia y Navegacion de la Marina, Peru";
		AGENs[390] = "Coast &amp; Geodetic Survey Dept., Philippines";
		AGENs[400] = "Biuro Hydrograficzne Marynarki Wojennej, Poland";
		AGENs[401] = "Inland Navigation Office in Szczecin (Urzad Zeglugi Srodladowej w Szczecinie)";
		AGENs[410] = "Instituto Hidrografico, Portugal";
		AGENs[420] = "Head Department of Navigation &amp; Oceanography, Russian Federation";
		AGENs[425] = "Federal State Unitary Hydrographc Department";
		AGENs[430] = "Hydrographic Department, Singapore";
		AGENs[440] = "South African Navy Hydrographic Office, South Afrika (Rep. of)";
		AGENs[450] = "Instituto Hidrogr fico de la Marina, Spain";
		AGENs[460] = "National Aquatic Resources Agency, Sri Lanka";
		AGENs[470] = "Ministry of Transports, Maritime Affairs, Suriname";
		AGENs[480] = "Sjoekarteavdelningen, Sweden";
		AGENs[490] = "General Directorate of Ports, Syria";
		AGENs[500] = "Krom Utoksastr, Thailand";
		AGENs[505] = "Tonga Defence Services";
		AGENs[510] = "Trinidad &amp; Tobago Hydrographic Unit, Trinidad &amp; Tobago";
		AGENs[520] = "Seyir, Hidrografi ve Osinografi Dairesi Baskanligi, Turkey";
		AGENs[530] = "Ministry of Communications";
		AGENs[540] = "Hydrographic Office, UK";
		AGENs[541] = "UKHO Royal Navy";
		AGENs[550] = "Office of Coast Survey, USA";
		AGENs[551] = "National Imagery and Mapping Agency, USA";
		AGENs[552] = "Naval Oceanography Command, USA";
		AGENs[553] = "US Army Corps of Engineers";
		AGENs[554] = "National Geospatial-Intelligence Agency Department of Defense (NGA)";
		AGENs[560] = "Servicio de Oceanografia, Hidrografia y Meteorologia de la Armada, Uruguay";
		AGENs[570] = "Direccion de Hidrografia y Navegacion, Venezuela";
		AGENs[580] = "Hydrographic Institute of the Navy, Yugoslavia";
		AGENs[590] = "Direction de la Marine et des Voies Navigables, Zaire";
		AGENs[600] = "Sherbimi Hidrografik Shqiptar, Albania";
		AGENs[620] = "Not known, Angola";
		AGENs[625] = "Ministry of Infrastructure, Communications & Utilities";
		AGENs[630] = "Department of Marine Services and Merchant Shipping, Antigua and Barbuda";
		AGENs[640] = "Not known, Aruba";
		AGENs[645] = "Azerbaijan Navy";
		AGENs[650] = "Department of Lands and Surveys, Bahamas";
		AGENs[660] = "Department of Hydrography, Bangladesh";
		AGENs[670] = "Barbados Port Authority, Barbados";
		AGENs[680] = "Not known, Belize";
		AGENs[690] = "Direction Generale du Port Autonome de Cotonou, Benin";
		AGENs[695] = "Ministry of Works, Engineering and Housing";
		AGENs[700] = "Servicio de Hidrografia Naval, Bolivia";
		AGENs[705] = "Chief Minister’s Office";
		AGENs[710] = "Department of Marine, Brunei Darussalam";
		AGENs[715] = "Survey Department";
		AGENs[720] = "Hidrografska Sluzhba Pri Ministerstvo Na Otbranata, Bulgaria";
		AGENs[730] = "Service de l&apos;Hydraulique et des Voies Navigables, Cambodia";
		AGENs[740] = "Office National des Ports du Cameroun, Cameroon";
		AGENs[750] = "Direccao Geral da Marinha Mercante, Cape Verde";
		AGENs[755] = "Governor’s Office";
		AGENs[760] = "Ministerio de Defensa Nacional, Armada Nacional, Direccion General Maritima, Colombia";
		AGENs[770] = "Not known, Comoros";
		AGENs[780] = "Direction du Port de Pointe-Noire, Congo";
		AGENs[790] = "Department of Trade Labour and Transport, Cook Islands";
		AGENs[800] = "Ministerio de Obras Publicas y Transportes, Costa Rica";
		AGENs[810] = "Direction G_n_rale du Port Autonome d&apos;Abidjan, Cote-d&apos;Ivoire";
		AGENs[820] = "Ministere du Port et des Affaires Maritimes, Djibuti";
		AGENs[830] = "Not known, Dominica";
		AGENs[840] = "Instituto Geografico Nacional, El Salvador";
		AGENs[850] = "Not known, Equatorial Guinea";
		AGENs[860] = "Port and Maritime Transport Authority, Eritrea";
		AGENs[870] = "Tuletorni - Huedrograafiatalitus, Estonia";
		AGENs[880] = "Ministry of Transport and Communications, Ethiopia";
		AGENs[890] = "Service de la Signalisation Maritime, Gabon";
		AGENs[900] = "Gambia Ports Authority, Gambia";
		AGENs[905] = "Maritime Transport Agency of Georgia, Division of Hydrographic Service";
		AGENs[910] = "Ghana Ports and Harbours Authority, Ghana";
		AGENs[920] = "Grenada Ports Authority, Grenada";
		AGENs[930] = "Minist_re des Transports et Travaux Publics, Guinea";
		AGENs[940] = "Servicos da Marinha, Guinea-Bissau";
		AGENs[950] = "Transport and Harbours Department, Guyana";
		AGENs[960] = "Service Maritime et de Navigation d&apos;Haiti, Haiti";
		AGENs[970] = "Departamento de Geologia e Hidrografia, Honduras";
		AGENs[980] = "Marine Department, Iraq";
		AGENs[990] = "Department of the Marine, Ireland";
		AGENs[1000] = "Administration of Shipping and Ports, Israel";
		AGENs[1001] = "Survey of Israel";
		AGENs[1002] = "Israel Navy";
		AGENs[1010] = "Harbour Master&apos;s Department, Jamaica";
		AGENs[1020] = "The Ports Corporation, Jordan";
		AGENs[1030] = "Survey of Kenya, Kenya";
		AGENs[1040] = "Ministry of Transport and Communications, Kiribati";
		AGENs[1050] = "Ministry of Communications, Kuwait";
		AGENs[1060] = "Latvijas Hidrografijas Dienests, Latvia";
		AGENs[1070] = "Service du Transport Maritime, Lebanon";
		AGENs[1080] = "Ministry of Lands, Mines and Energy, Liberia";
		AGENs[1090] = "Not known, Libyan Arab Jamahiriya";
		AGENs[1100] = "Klaipeda State Seaport Authority, Lithuania";
		AGENs[1110] = "Foiben-Taosarintanin&apos;i Madagasikara, Madagascar";
		AGENs[1120] = "Hydrographic Survey Unit, Malawi";
		AGENs[1121] = "Marine Department";
		AGENs[1130] = "Department of Information and Broadcasting, Maldives";
		AGENs[1140] = "Malta Maritime Authority Ports Directorate, Malta";
		AGENs[1150] = "Ministry of Resources and Development, Marshall Islands";
		AGENs[1160] = "Ministere de la Defense Nationale, Mauritania";
		AGENs[1170] = "Ministry of Housing, Lands and Town and Country Planning, Mauritius";
		AGENs[1180] = "Direccion General de Oceanografia Naval, Mexiko";
		AGENs[1190] = "Not known, Micronesia (Federated State of)";
		AGENs[1197] = "Montserrat Port Authority";
		AGENs[1200] = "Service Hydrographique et Oceanographique de la Marine Royale, Morocco";
		AGENs[1210] = "Instituto Nacional de Hidrografia e Navegacao, Mozambique";
		AGENs[1220] = "Naval Hydrographic Office, Myanmar";
		AGENs[1225] = "Institute of Hydrometeorology and Seismology";
		AGENs[1230] = "Not known, Namibia";
		AGENs[1240] = "Nauru Phosphate Corporation, Nauru";
		AGENs[1250] = "Secretaria de Planificacion y Presupuesto de la Presidencia de la Republica, Instituto Nicaraguense de Estudios Territoriales, Nicaragua";
		AGENs[1255] = "Lands and Survey Division";
		AGENs[1260] = "Bureau of Domestic Affairs, Palau";
		AGENs[1270] = "Instituto Geografico Nacional, Panama";
		AGENs[1280] = "Direccion de Hidrografia y Navegacion, Paraguay";
		AGENs[1290] = "Ministry of Municipal Affairs and Agriculture, Qatar";
		AGENs[1300] = "Directia Hidrografica Maritima, Romania";
		AGENs[1310] = "St. Christopher Air and Sea Ports Authority, Hydrographic Service, Saint Kitts and Nevis";
		AGENs[1320] = "Ministry of Planning, Personnel Establishment and Training, Saint Lucia";
		AGENs[1330] = "Ministry of Communications and Works, Saint Vincent and Grenadines";
		AGENs[1340] = "Ministry of Transport, Marine and Shipping Division, Samoa";
		AGENs[1350] = "Not known, Sao Tombe and Principe";
		AGENs[1360] = "Military Survey Department, Hydrographic Section, Saudi Arabia";
		AGENs[1365] = "General Authority for Survey and Geospatial Information (GEOSA)";
		AGENs[1370] = "Ministere de l&apos;Equipement, des Transports et de la Mer, Senegal";
		AGENs[1380] = "Hydrographic and Topographic Brigade, Seychelles";
		AGENs[1390] = "Department of Transport and Communications, Sierra Leone";
		AGENs[1400] = "Not known, Slovenia";
		AGENs[1410] = "Solomon Islands Hydrographic Unit, Solomon Islands";
		AGENs[1420] = "Somali Hydrographic Office, Marine Department, Ministry of Marine Transports and Ports, Somalia";
		AGENs[1430] = "Survey Department, Sudan";
		AGENs[1440] = "Tanzania Harbours Authority, Tanzania";
		AGENs[1441] = "Tanzania Ports Authority (TPA)";
		AGENs[1450] = "University of Benin, Togo";
		AGENs[1460] = "Not known, Tokelau";
		AGENs[1470] = "Service Hydrographique et Oceanographique, Armee de Mer, Ministere de la Defense Nationale, Tunisia";
		AGENs[1475] = "Governor’s Office";
		AGENs[1480] = "Ministry of Labour, Works and Communications, Tuvalu";
		AGENs[1485] = "Commissioner for Transport Regulation";
		AGENs[1490] = "National Agency of Marine Research and Technology, Ukraine";
		AGENs[1500] = "Vanuatu Hydrographic Unit, Vanuata";
		AGENs[1510] = "Not known, Vietnam";
		AGENs[1511] = "Vietnam Maritime Safety Corporation (VMSC)";
		AGENs[1512] = "Viet Nam Maritime Safety-South (VMS-S)";
		AGENs[1513] = "Maritime Geospatial Branch (MGB)";
		AGENs[1514] = "Maritime Geospatial Branch (MGB)";
		AGENs[1515] = "UKHO Royal Navy";
		AGENs[1516] = "Dubai Municipality Survey Department (DMSD)";
		AGENs[1517] = "Service Hydrographique des Forces Navales";
		AGENs[1518] = "Abu Dhabi Maritime";
		AGENs[1520] = "Ministry of Communications, Yemen Ports and Shipping Corporation, Yemen Ports Authority, Yemen";
		AGENs[1600] = "Antarctic Treaty Consultative Committee";
		AGENs[1610] = "International Radio Consultative Committee";
		AGENs[1620] = "Comite International Radio-Maritime";
		AGENs[1630] = "IHO Data Centre for Digital Bathymetry";
		AGENs[1640] = "Digital Geographic Information Working Group";
		AGENs[1650] = "European Communities Commission";
		AGENs[1660] = "European Harbour Masters Association";
		AGENs[1670] = "Food and Agriculture Organization";
		AGENs[1680] = "Federation Internationale des Geometres";
		AGENs[1690] = "International Atomic Energy Agency";
		AGENs[1700] = "International Association of Geodesy";
		AGENs[1710] = "International Association of Institutes of Navigation";
		AGENs[1720] = "International Association of Lighthouse Authorities";
		AGENs[1730] = "International Association of Ports and Harbours";
		AGENs[1740] = "International Cartographic Association";
		AGENs[1750] = "International Cable Protection Committee";
		AGENs[1760] = "International Chamber of Shipping";
		AGENs[1770] = "International Commission for the Scientific Exploration of the Mediterranean";
		AGENs[1780] = "International Council of Scientific Unions";
		AGENs[1790] = "International Electrotechnical Commission";
		AGENs[1800] = "International Geographical Union";
		AGENs[1810] = "International Hydrographic Organization";
		AGENs[1820] = "International Maritime Academy";
		AGENs[1830] = "International Maritime Organization";
		AGENs[1840] = "International Maritime Satellite Organization";
		AGENs[1850] = "Intergovernmental Oceanographic Commission";
		AGENs[1860] = "International Organization for Standardization";
		AGENs[1870] = "International Society for Photogrammetry and Remote Sensing";
		AGENs[1880] = "International Telecommunication Union";
		AGENs[1890] = "International Union of Geodesy and Geophysics";
		AGENs[1900] = "International Union of Surveying and Mapping";
		AGENs[1910] = "Oil Companies International Marine Forum";
		AGENs[1920] = "Pan American Institute of Geography and History";
		AGENs[1930] = "Radio Technical Commission for Maritime Services";
		AGENs[1940] = "Scientific Commission on Antarctic Research";
		AGENs[1950] = "The Hydrographic Society";
		AGENs[1960] = "World Meteorological Organization";
		AGENs[1970] = "United Nations, Office for Ocean Affairs and Law of the Sea";
		AGENs[2010] = "Co-operating Hydrographic Offices in the Malacca and Singapore Straits (Indonesia, Japan, Malaysia and Singapore)";
		AGENs[2020] = "PRIMAR - European ENC Coordinating Centre";
		AGENs[2030] = "International Centre for ENC (IC-ENC)";
		AGENs[2040] = "East Asia Hydrographic Commission (EAHC)";
		AGENs[2041] = "HyCAM Solutions LLP";
		AGENs[3817] = "BMT ARGOSS Ltd";
		AGENs[3878] = "OpenSeaMap.Org";
		AGENs[3879] = "Naval Meteorological &Oceanographic Office, R.O.C. Taiwan";
		AGENs[6682] = "ARAMCO";
		AGENs[7196] = "CARIS";
		AGENs[7453] = "Amt fuer Geoinformationswesen der Bundeswehr";
		AGENs[7710] = "TerraNautical Data, Inc.";
		AGENs[7967] = "Force Technology, Danish Maritime Institute";
		AGENs[7969] = "Vituki Water Resources Research Centre Hungary";
		AGENs[7970] = "Navionics S.p.A.";
		AGENs[7971] = "Navionics test and sample datasets";
		AGENs[7972] = "Kingway Technology Co";
		AGENs[7973] = "Laser-Scan Ltd";
		AGENs[7974] = "Channel of Moscow";
		AGENs[7975] = "Nautical Data International, Inc.";
		AGENs[7976] = "Offshore Charts Ltd.";
		AGENs[7977] = "Port Of London";
		AGENs[7978] = "Quality Positioning Services";
		AGENs[7979] = "Rijkswaterstaat";
		AGENs[7980] = "Austrian Supreme Shippig Authority";
		AGENs[7981] = "UKHO - private production";
		AGENs[7982] = "ENC Center, National Taiwan Ocean University";
		AGENs[7983] = "The Volga-Baltic State Territorial Department for Waterways Management and Navigation";
		AGENs[7984] = "Wasser- und Schiffahrtsverwaltung des Bundes - Wasser- und Schiffahrtsdirektion S_d-West";
		AGENs[7985] = "Noorderzon Software";
		AGENs[7986] = "Tér-Team Ltd., Budapest";
		AGENs[7987] = "JS Co Geocentre-Consulting, Moscow";
		AGENs[10794] = "Azienda Regionale Navigazione Interna (ARNI)";
		AGENs[11051] = "Bundesanstalt für Wasserbau, Karlsruhe";
		AGENs[11308] = "IIC Technologies";
		AGENs[11565] = "SVP, s.p., OZ Bratislava";
		AGENs[11822] = "Euronav Ltd UK";
		AGENs[11973] = "Chart Pilot Ltd.";
		AGENs[12004] = "QUADRANT-ENC";
		AGENs[12055] = "DMER, Zagreb";
		AGENs[12056] = "Innovative Navigation GmbH";
		AGENs[12060] = "MARIN (Maritime Research Institute Netherlands)";
		AGENs[12061] = "Hochschule Bremen (Nautik)";
		AGENs[12063] = "PLOVPUT Beograd";
		AGENs[12065] = "Port of Rotterdam";
		AGENs[12079] = "Ssangyong Information &amp; Communications Corp.";
		AGENs[12083] = "C-Map";
		AGENs[12084] = "Kamvodput";
		AGENs[12093] = "Transas Marine";
		AGENs[12094] = "ULTRANS TM srl";
		AGENs[12095] = "The Volga State Territorial Department for Waterways";
		AGENs[12096] = "Austrian Waterways Authority";
		AGENs[12097] = "e-MLX, Korea";
		AGENs[12099] = "Land Information New Zealand Hydrographic Services";
		AGENs[14906] = "Azovo-Donskoe State Basin Waterway and Shipping Authority";
		AGENs[15163] = "AEMDR, Rousse, Bulgaria";
		AGENs[15420] = "Command & Control Technologies GmbH";
		AGENs[15934] = "Development Centre for Ship Technology and Transport Systems, Germany";
		AGENs[16012] = "Public Works and Government Services Canada - Pacific Region";
		AGENs[16035] = "FPAEMDR DRIIREST";
		AGENs[16038] = "Aero Karta Complex Ltd";
		AGENs[16191] = "Finnish Navy";
		AGENs[16193] = "HYPACK, Inc.";
		AGENs[16194] = "ICAN";
		AGENs[16199] = "Raymarine Ltd";
		AGENs[16200] = "Ocean Surveys Inc.";
		AGENs[16201] = "Pechora Waterways and Navigation Board";
		AGENs[16203] = "A.F.D.J. R.A. Galati";
		AGENs[16204] = "Science Applications International Corp.";
		AGENs[16205] = "Tresco Navigation Systems";
		AGENs[16206] = "US Army Corps of Engineers - Channel Condition Data";
		AGENs[16207] = "The Volga-Don Waterways And Navigation Board";
		AGENs[16208] = "Wasserschutzpolizei-Schule";
		AGENs[19018] = "Arctic and Antarctic Research Institute (AARI) of the Russian Federal Service for Hydrometeorology and Environmental Monitoring (Roshydromet)";
		AGENs[19275] = "BaikalChart, Russia";
		AGENs[19532] = "Rheinschifffahrtsdirektion (RSD) Basel";
		AGENs[20046] = "Environmental Systems Research Institute (ESRI)";
		AGENs[20122] = "GEOMOD";
		AGENs[20127] = "SHOM test data";
		AGENs[20306] = "Canadian Ice Service";
		AGENs[20311] = "MeteoConsult";
		AGENs[20315] = "MD Atlantic Technologies";
		AGENs[20316] = "ADVETO Advanced Technology AB";
		AGENs[20317] = "OOO Tekhpromcomplect";
		AGENs[20318] = "Center for Coastal & Ocean Mapping/Joint Hydrographic Center, University of New Hampshire";
		AGENs[20319] = "Voies Navigables de France (VNF)";
		AGENs[20320] = "Fachstelle fuer Geoinformationen Sued beim WSA Regensburg";
		AGENs[20323] = "C-Map Russia";
		AGENs[23130] = "American Commercial Lines (ACL), Inc.";
		AGENs[23644] = "CRUP d.o.o., Croatia";
		AGENs[24158] = "River Transport Authority (RTA), Egypt";
		AGENs[24168] = "SeaZone Solutions";
		AGENs[24181] = "Bremer Schiffsmeldedienst";
		AGENs[24203] = "Wasser- und Schifffahrtsverwaltung des Bundes - WSA Bremerhaven";
		AGENs[24418] = "European Inland ECDIS Expert Group";
		AGENs[24423] = "NAVTRON SRL";
		AGENs[24425] = "Safe Trip SA, Argentina";
		AGENs[24427] = "State Federal Unitary Enterprise NW Regional Production Centre of Geoinformation and Mine Surveying Centre, \"Sevzapgeoinform\" (Russia)";
		AGENs[24430] = "United Kingdom Royal Navy";
		AGENs[24432] = "Wasser- und Schifffahrtsverwaltung des Bundes - WSA Cuxhaven";
		AGENs[24455] = "TEC Asociados";
		AGENs[27242] = "AMEC";
		AGENs[27499] = "C-Tech SRL, Romania";
		AGENs[28233] = "Navtor AS";
		AGENs[28243] = "Panama Canal Authority";
		AGENs[28249] = "Mercuries Data Systems Ltd.";
		AGENs[28266] = "Hochschule Wismar Bereich Seefahrt (MSCW)";
		AGENs[28542] = "U.S. Geological Survey (USGS) - Coastal and Marine Geology";
		AGENs[31354] = "Azerbaijan Navy, Service of Navigation and Oceanography";
		AGENs[31868] = "SevenCs AG &amp; Co KG";
		AGENs[32264] = "Latincomp";
		AGENs[32298] = "ChartCo Limited";
		AGENs[32320] = "Marine Technology sp. o.o.";
		AGENs[32323] = "PETROBRAS";
		AGENs[32328] = "Australian Hydrographic Office - Provisional and sample datasets";
		AGENs[32641] = "Petroslav Hydroservice, Russia";
		AGENs[32651] = "The Federal Service of Geodesy and Cartography of Russia";
		AGENs[32652] = "Centre Sevzapgeoinform (SZGI)";
		AGENs[32653] = "Terra Corp";
		AGENs[32655] = "De Vlaamse Waterweg";
		AGENs[32656] = "Waterwegen en Zeekanaal";
		AGENs[35466] = "HSA Systems Pty Ltd";
		AGENs[35980] = "Seebyte Ltd.";
		AGENs[36363] = "Abris, Llc";
		AGENs[36376] = "ATLAS ELEKTRONIK GmbH";
		AGENs[39578] = "CherSoft Ltd";
		AGENs[39624] = "National Navigation Authority of the Czech Republic";
		AGENs[40092] = "Chartworld Gmbh";
		AGENs[40865] = "Hamburg Port Authority";
		AGENs[40876] = "Solutions from Silicon, Sydney";
		AGENs[40877] = "Tresco Engineering bvba";
		AGENs[40883] = "Nobeltec, Inc";
		AGENs[42000] = "Marine Geodesy LLC";
		AGENs[42001] = "PD Ports";
		AGENs[42002] = "The Enisei State Territorial Department for Waterways";
		AGENs[42003] = "David Evans and Associates, Inc. | Marine Services Division";
		AGENs[42004] = "The Severnaya Dvina State Territorial Department for Waterways";
		AGENs[42005] = "TCarta Marine";
		AGENs[42006] = "Terra OOO";
		AGENs[42007] = "Department of Transport Western Australia";
		AGENs[42009] = "Service Public de Wallonie";
		AGENs[42010] = "Nautical Publications Gmbh";
		AGENs[42011] = "OceanWise";
		AGENs[42012] = "Port of Antwerp (Havenbedrijf Antwerpen NV van publiek recht)";
		AGENs[42013] = "Grand Port Maritime du Havre";
		AGENs[42014] = "India National Hydrographic Office - Miscellaneous";
		AGENs[42015] = "Elbe Pilots Germany";
		AGENs[42016] = "Grand Port Maritime de Rouen";
		AGENs[42017] = "FB Imray Laurie Norie and Wilson GmbH (FB Imray)";
		AGENs[42018] = "Federal Agency for Maritime and River Transport (FAMRT)";
		AGENs[42019] = "Port de Barcelona, España";
		AGENs[42020] = "CoVadem";
		AGENs[42021] = "Sorlingas Data Services Ltd";
		AGENs[42022] = "MAPMEDIA";
		AGENs[42023] = "Meritaito Ltd (Arctia Group)";
		AGENs[42024] = "MORIS LLC (Marine and River Information Systems Llc)";
		AGENs[42025] = "Lloyd’s Register Voyage AS";
		AGENs[42026] = "Mapitech Ltd";
		AGENs[42027] = "NAUTITEC GmbH & Co. KG";
		AGENs[42028] = "Hydrographic Science Research Center, The University of Southern Mississippi";
		AGENs[42029] = "Sii Tech Inc.";
		AGENs[43456] = "VietNav Ltd, VIETNAM";
		AGENs[44444] = "Associated British Ports Southampton";
		AGENs[44445] = "ConcENC OOO";
		AGENs[44446] = "CTC JSC";
		AGENs[44447] = "EGS Survey Pty Ltd";
		AGENs[44448] = "North Caspian Operating Company N.V. (NCOC)";
		AGENs[44449] = "SSG Navigation L.L.C";
		AGENs[44450] = "Port de Bruxelles / Haven van Brussel";
		AGENs[44451] = "Servicios Hidrograficos Punta Brava C.A.";
		AGENs[44452] = "Argonav GmbH";
		AGENs[44453] = "UMI SAN";
		AGENs[44454] = "Hydrographica AB";

		return AGENs;
	}

	std::map<uint16_t, std::string> const S57Dicts::AGENs = S57Dicts::init_AGENs();

	bool S57Dicts::is_valid_AGEN( uint16_t value )
	{
		std::map<uint16_t, std::string>::const_iterator it_begin = S57Dicts::AGENs.begin();
		std::map<uint16_t, std::string>::const_iterator it_end = S57Dicts::AGENs.end();
		for(std::map<uint16_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// DSTR

	std::map<uint8_t, std::string> S57Dicts::init_DSTRs()
	{
		std::map<uint8_t, std::string> DSTRs;

		DSTRs[1] = "Cartographic Spaghetti";
		DSTRs[2] = "Chain-node";
		DSTRs[3] = "Planar graph";
		DSTRs[4] = "Full topology";
		DSTRs[5] = "Topology is not relevant";

		return DSTRs;
	}

	std::map<uint8_t, std::string> const S57Dicts::DSTRs = S57Dicts::init_DSTRs();

	bool S57Dicts::is_valid_DSTR( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::DSTRs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::DSTRs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// COUN

	std::map<uint8_t, std::string> S57Dicts::init_COUNs()
	{
		std::map<uint8_t, std::string> COUNs;

		COUNs[1] = "Latitude/Longitude";
		COUNs[2] = "Easting/Northing";
		COUNs[3] = "Units of the chart/map";

		return COUNs;
	}

	std::map<uint8_t, std::string> const S57Dicts::COUNs = S57Dicts::init_COUNs();

	bool S57Dicts::is_valid_COUN( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::COUNs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::COUNs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// PRIM

	std::map<uint8_t, std::string> S57Dicts::init_PRIMs()
	{
		std::map<uint8_t, std::string> PRIMs;

		PRIMs[1] = "Point";
		PRIMs[2] = "Line";
		PRIMs[3] = "Area";
		PRIMs[255] = "Object does not directly reference any spatial object";

		return PRIMs;
	}

	std::map<uint8_t, std::string> const S57Dicts::PRIMs = S57Dicts::init_PRIMs();

	bool S57Dicts::is_valid_PRIM( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::PRIMs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::PRIMs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// RUIN

	std::map<uint8_t, std::string> S57Dicts::init_RUINs()
	{
		std::map<uint8_t, std::string> RUINs;

		RUINs[1] = "Insert";
		RUINs[2] = "Delete";
		RUINs[3] = "Modify";

		return RUINs;
	}

	std::map<uint8_t, std::string> const S57Dicts::RUINs = S57Dicts::init_RUINs();

	bool S57Dicts::is_valid_RUIN( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::RUINs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::RUINs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// OBJL

	std::map<uint16_t, std::string> S57Dicts::init_OBJLs()
	{
		std::map<uint16_t, std::string> OBJLs;

		OBJLs[1] = "ADMARE";
		OBJLs[2] = "AIRARE";
		OBJLs[3] = "ACHBRT";
		OBJLs[4] = "ACHARE";
		OBJLs[5] = "BCNCAR";
		OBJLs[6] = "BCNISD";
		OBJLs[7] = "BCNLAT";
		OBJLs[8] = "BCNSAW";
		OBJLs[9] = "BCNSPP";
		OBJLs[10] = "BERTHS";
		OBJLs[11] = "BRIDGE";
		OBJLs[12] = "BUISGL";
		OBJLs[13] = "BUAARE";
		OBJLs[14] = "BOYCAR";
		OBJLs[15] = "BOYINB";
		OBJLs[16] = "BOYISD";
		OBJLs[17] = "BOYLAT";
		OBJLs[18] = "BOYSAW";
		OBJLs[19] = "BOYSPP";
		OBJLs[20] = "CBLARE";
		OBJLs[21] = "CBLOHD";
		OBJLs[22] = "CBLSUB";
		OBJLs[23] = "CANALS";
		OBJLs[24] = "CANBNK";
		OBJLs[25] = "CTSARE";
		OBJLs[26] = "CAUSWY";
		OBJLs[27] = "CTNARE";
		OBJLs[28] = "CHKPNT";
		OBJLs[29] = "CGUSTA";
		OBJLs[30] = "COALNE";
		OBJLs[31] = "CONZNE";
		OBJLs[32] = "COSARE";
		OBJLs[33] = "CTRPNT";
		OBJLs[34] = "CONVYR";
		OBJLs[35] = "CRANES";
		OBJLs[36] = "CURENT";
		OBJLs[37] = "CUSZNE";
		OBJLs[38] = "DAMCON";
		OBJLs[39] = "DAYMAR";
		OBJLs[40] = "DWRTCL";
		OBJLs[41] = "DWRTPT";
		OBJLs[42] = "DEPARE";
		OBJLs[43] = "DEPCNT";
		OBJLs[44] = "DISMAR";
		OBJLs[45] = "DOCARE";
		OBJLs[46] = "DRGARE";
		OBJLs[47] = "DRYDOC";
		OBJLs[48] = "DMPGRD";
		OBJLs[49] = "DYKCON";
		OBJLs[50] = "EXEZNE";
		OBJLs[51] = "FAIRWY";
		OBJLs[52] = "FNCLNE";
		OBJLs[53] = "FERYRT";
		OBJLs[54] = "FSHZNE";
		OBJLs[55] = "FSHFAC";
		OBJLs[56] = "FSHGRD";
		OBJLs[57] = "FLODOC";
		OBJLs[58] = "FOGSIG";
		OBJLs[59] = "FORSTC";
		OBJLs[60] = "FRPARE";
		OBJLs[61] = "GATCON";
		OBJLs[62] = "GRIDRN";
		OBJLs[63] = "HRBARE";
		OBJLs[64] = "HRBFAC";
		OBJLs[65] = "HULKES";
		OBJLs[66] = "ICEARE";
		OBJLs[67] = "ICNARE";
		OBJLs[68] = "ISTZNE";
		OBJLs[69] = "LAKARE";
		OBJLs[70] = "LAKSHR";
		OBJLs[71] = "LNDARE";
		OBJLs[72] = "LNDELV";
		OBJLs[73] = "LNDRGN";
		OBJLs[74] = "LNDMRK";
		OBJLs[75] = "LIGHTS";
		OBJLs[76] = "LITFLT";
		OBJLs[77] = "LITVES";
		OBJLs[78] = "LOCMAG";
		OBJLs[79] = "LOKBSN";
		OBJLs[80] = "LOGPON";
		OBJLs[81] = "MAGVAR";
		OBJLs[82] = "MARCUL";
		OBJLs[83] = "MIPARE";
		OBJLs[84] = "MORFAC";
		OBJLs[85] = "NAVLNE";
		OBJLs[86] = "OBSTRN";
		OBJLs[87] = "OFSPLF";
		OBJLs[88] = "OSPARE";
		OBJLs[89] = "OILBAR";
		OBJLs[90] = "PILPNT";
		OBJLs[91] = "PILBOP";
		OBJLs[92] = "PIPARE";
		OBJLs[93] = "PIPOHD";
		OBJLs[94] = "PIPSOL";
		OBJLs[95] = "PONTON";
		OBJLs[96] = "PRCARE";
		OBJLs[97] = "PRDARE";
		OBJLs[98] = "PYLONS";
		OBJLs[99] = "RADLNE";
		OBJLs[100] = "RADRNG";
		OBJLs[101] = "RADRFL";
		OBJLs[102] = "RADSTA";
		OBJLs[103] = "RTPBCN";
		OBJLs[104] = "RDOCAL";
		OBJLs[105] = "RDOSTA";
		OBJLs[106] = "RAILWY";
		OBJLs[107] = "RAPIDS";
		OBJLs[108] = "RCRTCL";
		OBJLs[109] = "RECTRC";
		OBJLs[110] = "RCTLPT";
		OBJLs[111] = "RSCSTA";
		OBJLs[112] = "RESARE";
		OBJLs[113] = "RETRFL";
		OBJLs[114] = "RIVERS";
		OBJLs[115] = "RIVBNK";
		OBJLs[116] = "ROADWY";
		OBJLs[117] = "RUNWAY";
		OBJLs[118] = "SNDWAV";
		OBJLs[119] = "SEAARE";
		OBJLs[120] = "SPLARE";
		OBJLs[121] = "SBDARE";
		OBJLs[122] = "SLCONS";
		OBJLs[123] = "SISTAT";
		OBJLs[124] = "SISTAW";
		OBJLs[125] = "SILTNK";
		OBJLs[126] = "SLOTOP";
		OBJLs[127] = "SLOGRD";
		OBJLs[128] = "SMCFAC";
		OBJLs[129] = "SOUNDG";
		OBJLs[130] = "SPRING";
		OBJLs[131] = "SQUARE";
		OBJLs[132] = "STSLNE";
		OBJLs[133] = "SUBTLN";
		OBJLs[134] = "SWPARE";
		OBJLs[135] = "TESARE";
		OBJLs[136] = "TS_PRH";
		OBJLs[137] = "TS_PNH";
		OBJLs[138] = "TS_PAD";
		OBJLs[139] = "TS_TIS";
		OBJLs[140] = "T_HMON";
		OBJLs[141] = "T_NHMN";
		OBJLs[142] = "T_TIMS";
		OBJLs[143] = "TIDEWY";
		OBJLs[144] = "TOPMAR";
		OBJLs[145] = "TSELNE";
		OBJLs[146] = "TSSBND";
		OBJLs[147] = "TSSCRS";
		OBJLs[148] = "TSSLPT";
		OBJLs[149] = "TSSRON";
		OBJLs[150] = "TSEZNE";
		OBJLs[151] = "TUNNEL";
		OBJLs[152] = "TWRTPT";
		OBJLs[153] = "UWTROC";
		OBJLs[154] = "UNSARE";
		OBJLs[155] = "VEGATN";
		OBJLs[156] = "WATTUR";
		OBJLs[157] = "WATFAL";
		OBJLs[158] = "WEDKLP";
		OBJLs[159] = "WRECKS";
		OBJLs[160] = "TS_FEB";
		OBJLs[300] = "M_ACCY";
		OBJLs[301] = "M_CSCL";
		OBJLs[302] = "M_COVR";
		OBJLs[303] = "M_HDAT";
		OBJLs[304] = "M_HOPA";
		OBJLs[305] = "M_NPUB";
		OBJLs[306] = "M_NSYS";
		OBJLs[307] = "M_PROD";
		OBJLs[308] = "M_QUAL";
		OBJLs[309] = "M_SDAT";
		OBJLs[310] = "M_SREL";
		OBJLs[311] = "M_UNIT";
		OBJLs[312] = "M_VDAT";
		OBJLs[400] = "C_AGGR";
		OBJLs[401] = "C_ASSO";
		OBJLs[402] = "C_STAC";
		OBJLs[500] = "$AREAS";
		OBJLs[501] = "$LINES";
		OBJLs[502] = "$CSYMB";
		OBJLs[503] = "$COMPS";
		OBJLs[504] = "$TEXTS";

		return OBJLs;
	}

	const std::map<uint16_t, std::string> S57Dicts::OBJLs = S57Dicts::init_OBJLs();

	bool S57Dicts::is_valid_OBJL( uint16_t value )
	{
		std::map<uint16_t, std::string>::const_iterator it_begin = S57Dicts::OBJLs.begin();
		std::map<uint16_t, std::string>::const_iterator it_end = S57Dicts::OBJLs.end();
		for(std::map<uint16_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// OBJLname

	std::map<uint16_t, std::string> S57Dicts::init_OBJLnames()
	{
		std::map<uint16_t, std::string> OBJLnames;

		OBJLnames[1] = "Administration area (Named)";
		OBJLnames[2] = "Airport / airfield";
		OBJLnames[3] = "Anchor berth";
		OBJLnames[4] = "Anchorage area";
		OBJLnames[5] = "Beacon, cardinal";
		OBJLnames[6] = "Beacon, isolated danger";
		OBJLnames[7] = "Beacon, lateral";
		OBJLnames[8] = "Beacon, safe water";
		OBJLnames[9] = "Beacon, special purpose/general";
		OBJLnames[10] = "Berth";
		OBJLnames[11] = "Bridge";
		OBJLnames[12] = "Building, single";
		OBJLnames[13] = "Built-up area";
		OBJLnames[14] = "Buoy, cardinal";
		OBJLnames[15] = "Buoy, installation";
		OBJLnames[16] = "Buoy, isolated danger";
		OBJLnames[17] = "Buoy, lateral";
		OBJLnames[18] = "Buoy, safe water";
		OBJLnames[19] = "Buoy, special purpose/general";
		OBJLnames[20] = "Cable area";
		OBJLnames[21] = "Cable, overhead";
		OBJLnames[22] = "Cable, submarine";
		OBJLnames[23] = "Canal";
		OBJLnames[24] = "Canal bank";
		OBJLnames[25] = "Cargo transshipment area";
		OBJLnames[26] = "Causeway";
		OBJLnames[27] = "Caution area";
		OBJLnames[28] = "Checkpoint";
		OBJLnames[29] = "Coastguard station";
		OBJLnames[30] = "Coastline";
		OBJLnames[31] = "Contiguous zone";
		OBJLnames[32] = "Continental shelf area";
		OBJLnames[33] = "Control point";
		OBJLnames[34] = "Conveyor";
		OBJLnames[35] = "Crane";
		OBJLnames[36] = "Current - non - gravitational";
		OBJLnames[37] = "Custom zone";
		OBJLnames[38] = "Dam";
		OBJLnames[39] = "Daymark";
		OBJLnames[40] = "Deep water route centerline";
		OBJLnames[41] = "Deep water route part";
		OBJLnames[42] = "Depth area";
		OBJLnames[43] = "Depth contour";
		OBJLnames[44] = "Distance mark";
		OBJLnames[45] = "Dock area";
		OBJLnames[46] = "Dredged area";
		OBJLnames[47] = "Dry dock";
		OBJLnames[48] = "Dumping ground";
		OBJLnames[49] = "Dyke";
		OBJLnames[50] = "Exclusive Economic Zone";
		OBJLnames[51] = "Fairway";
		OBJLnames[52] = "Fence/wall";
		OBJLnames[53] = "Ferry route";
		OBJLnames[54] = "Fishery zone";
		OBJLnames[55] = "Fishing facility";
		OBJLnames[56] = "Fishing ground";
		OBJLnames[57] = "Floating dock";
		OBJLnames[58] = "Fog signal";
		OBJLnames[59] = "Fortified structure";
		OBJLnames[60] = "Free port area";
		OBJLnames[61] = "Gate";
		OBJLnames[62] = "Gridiron";
		OBJLnames[63] = "Harbour area (administrative)";
		OBJLnames[64] = "Harbour facility";
		OBJLnames[65] = "Hulk";
		OBJLnames[66] = "Ice area";
		OBJLnames[67] = "Incineration area";
		OBJLnames[68] = "Inshore traffic zone";
		OBJLnames[69] = "Lake";
		OBJLnames[70] = "Lake shore";
		OBJLnames[71] = "Land area";
		OBJLnames[72] = "Land elevation";
		OBJLnames[73] = "Land region";
		OBJLnames[74] = "Landmark";
		OBJLnames[75] = "Light";
		OBJLnames[76] = "Light float";
		OBJLnames[77] = "Light vessel";
		OBJLnames[78] = "Local magnetic anomaly";
		OBJLnames[79] = "Lock basin";
		OBJLnames[80] = "Log pond";
		OBJLnames[81] = "Magnetic variation";
		OBJLnames[82] = "Marine farm/culture";
		OBJLnames[83] = "Military practice area";
		OBJLnames[84] = "Mooring/warping facility";
		OBJLnames[85] = "Navigation line";
		OBJLnames[86] = "Obstruction";
		OBJLnames[87] = "Offshore platform";
		OBJLnames[88] = "Offshore production area";
		OBJLnames[89] = "Oil barrier";
		OBJLnames[90] = "Pile";
		OBJLnames[91] = "Pilot boarding place";
		OBJLnames[92] = "Pipeline area";
		OBJLnames[93] = "Pipeline, overhead";
		OBJLnames[94] = "Pipeline, submarine/on land";
		OBJLnames[95] = "Pontoon";
		OBJLnames[96] = "Precautionary area";
		OBJLnames[97] = "Production / storage area";
		OBJLnames[98] = "Pylon/bridge support";
		OBJLnames[99] = "Radar line";
		OBJLnames[100] = "Radar range";
		OBJLnames[101] = "Radar reflector";
		OBJLnames[102] = "Radar station";
		OBJLnames[103] = "Radar transponder beacon";
		OBJLnames[104] = "Radio calling-in point";
		OBJLnames[105] = "Radio station";
		OBJLnames[106] = "Railway";
		OBJLnames[107] = "Rapids";
		OBJLnames[108] = "Recommended route centerline";
		OBJLnames[109] = "Recommended track";
		OBJLnames[110] = "Recommended Traffic Lane Part";
		OBJLnames[111] = "Rescue station";
		OBJLnames[112] = "Restricted area";
		OBJLnames[113] = "Retro-reflector";
		OBJLnames[114] = "River";
		OBJLnames[115] = "River bank";
		OBJLnames[116] = "Road";
		OBJLnames[117] = "Runway";
		OBJLnames[118] = "Sand waves";
		OBJLnames[119] = "Sea area / named water area";
		OBJLnames[120] = "Sea-plane landing area";
		OBJLnames[121] = "Seabed area";
		OBJLnames[122] = "Shoreline Construction";
		OBJLnames[123] = "Signal station, traffic";
		OBJLnames[124] = "Signal station, warning";
		OBJLnames[125] = "Silo / tank";
		OBJLnames[126] = "Slope topline";
		OBJLnames[127] = "Sloping ground";
		OBJLnames[128] = "Small craft facility";
		OBJLnames[129] = "Sounding";
		OBJLnames[130] = "Spring";
		OBJLnames[131] = "Square";
		OBJLnames[132] = "Straight territorial sea baseline";
		OBJLnames[133] = "Submarine transit lane";
		OBJLnames[134] = "Swept Area";
		OBJLnames[135] = "Territorial sea area";
		OBJLnames[136] = "Tidal stream - harmonic prediction";
		OBJLnames[137] = "Tidal stream - non-harmonic prediction";
		OBJLnames[138] = "Tidal stream panel data";
		OBJLnames[139] = "Tidal stream - time series";
		OBJLnames[140] = "Tide - harmonic prediction";
		OBJLnames[141] = "Tide - non-harmonic prediction";
		OBJLnames[142] = "Tidal stream - time series";
		OBJLnames[143] = "Tideway";
		OBJLnames[144] = "Top mark";
		OBJLnames[145] = "Traffic Separation Line";
		OBJLnames[146] = "Traffic Separation Scheme  Boundary";
		OBJLnames[147] = "Traffic Separation Scheme Crossing";
		OBJLnames[148] = "Traffic Separation Scheme  Lane part";
		OBJLnames[149] = "Traffic Separation Scheme  Roundabout";
		OBJLnames[150] = "Traffic Separation Zone";
		OBJLnames[151] = "Tunnel";
		OBJLnames[152] = "Two-way route  part";
		OBJLnames[153] = "Underwater rock / awash rock";
		OBJLnames[154] = "Unsurveyed area";
		OBJLnames[155] = "Vegetation";
		OBJLnames[156] = "Water turbulence";
		OBJLnames[157] = "Waterfall";
		OBJLnames[158] = "Weed/Kelp";
		OBJLnames[159] = "Wreck";
		OBJLnames[160] = "Tidal stream - flood/ebb";
		OBJLnames[300] = "Accuracy of data";
		OBJLnames[301] = "Compilation scale of data";
		OBJLnames[302] = "Coverage";
		OBJLnames[303] = "Horizontal datum of data";
		OBJLnames[304] = "Horizontal datum shift parameters";
		OBJLnames[305] = "Nautical publication information";
		OBJLnames[306] = "Navigational system of marks";
		OBJLnames[307] = "Production information";
		OBJLnames[308] = "Quality of data";
		OBJLnames[309] = "Sounding datum";
		OBJLnames[310] = "Survey reliability";
		OBJLnames[311] = "Units of measurement of data";
		OBJLnames[312] = "Vertical datum of data";
		OBJLnames[400] = "Aggregation";
		OBJLnames[401] = "Association";
		OBJLnames[402] = "Stacked on/stacked under";
		OBJLnames[500] = "Cartographic area";
		OBJLnames[501] = "Cartographic line";
		OBJLnames[502] = "Cartographic symbol";
		OBJLnames[503] = "Compass";
		OBJLnames[504] = "Text";

		return OBJLnames;
	}

	const std::map<uint16_t, std::string> S57Dicts::OBJLnames = S57Dicts::init_OBJLnames();

	bool S57Dicts::is_valid_OBJLname( uint16_t value )
	{
		std::map<uint16_t, std::string>::const_iterator it_begin = S57Dicts::OBJLnames.begin();
		std::map<uint16_t, std::string>::const_iterator it_end = S57Dicts::OBJLnames.end();
		for(std::map<uint16_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// ATTL

	std::map<uint16_t, std::string> S57Dicts::init_ATTLs()
	{
		std::map<uint16_t, std::string> ATTLs;

		ATTLs[1] = "AGENCY";
		ATTLs[2] = "BCNSHP";
		ATTLs[3] = "BUISHP";
		ATTLs[4] = "BOYSHP";
		ATTLs[5] = "BURDEP";
		ATTLs[6] = "CALSGN";
		ATTLs[7] = "CATAIR";
		ATTLs[8] = "CATACH";
		ATTLs[9] = "CATBRG";
		ATTLs[10] = "CATBUA";
		ATTLs[11] = "CATCBL";
		ATTLs[12] = "CATCAN";
		ATTLs[13] = "CATCAM";
		ATTLs[14] = "CATCHP";
		ATTLs[15] = "CATCOA";
		ATTLs[16] = "CATCTR";
		ATTLs[17] = "CATCON";
		ATTLs[18] = "CATCOV";
		ATTLs[19] = "CATCRN";
		ATTLs[20] = "CATDAM";
		ATTLs[21] = "CATDIS";
		ATTLs[22] = "CATDOC";
		ATTLs[23] = "CATDPG";
		ATTLs[24] = "CATFNC";
		ATTLs[25] = "CATFRY";
		ATTLs[26] = "CATFIF";
		ATTLs[27] = "CATFOG";
		ATTLs[28] = "CATFOR";
		ATTLs[29] = "CATGAT";
		ATTLs[30] = "CATHAF";
		ATTLs[31] = "CATHLK";
		ATTLs[32] = "CATICE";
		ATTLs[33] = "CATINB";
		ATTLs[34] = "CATLND";
		ATTLs[35] = "CATLMK";
		ATTLs[36] = "CATLAM";
		ATTLs[37] = "CATLIT";
		ATTLs[38] = "CATMFA";
		ATTLs[39] = "CATMPA";
		ATTLs[40] = "CATMOR";
		ATTLs[41] = "CATNAV";
		ATTLs[42] = "CATOBS";
		ATTLs[43] = "CATOFP";
		ATTLs[44] = "CATOLB";
		ATTLs[45] = "CATPLE";
		ATTLs[46] = "CATPIL";
		ATTLs[47] = "CATPIP";
		ATTLs[48] = "CATPRA";
		ATTLs[49] = "CATPYL";
		ATTLs[50] = "CATQUA";
		ATTLs[51] = "CATRAS";
		ATTLs[52] = "CATRTB";
		ATTLs[53] = "CATROS";
		ATTLs[54] = "CATTRK";
		ATTLs[55] = "CATRSC";
		ATTLs[56] = "CATREA";
		ATTLs[57] = "CATROD";
		ATTLs[58] = "CATRUN";
		ATTLs[59] = "CATSEA";
		ATTLs[60] = "CATSLC";
		ATTLs[61] = "CATSIT";
		ATTLs[62] = "CATSIW";
		ATTLs[63] = "CATSIL";
		ATTLs[64] = "CATSLO";
		ATTLs[65] = "CATSCF";
		ATTLs[66] = "CATSPM";
		ATTLs[67] = "CATTSS";
		ATTLs[68] = "CATVEG";
		ATTLs[69] = "CATWAT";
		ATTLs[70] = "CATWED";
		ATTLs[71] = "CATWRK";
		ATTLs[72] = "CATZOC";
		ATTLs[73] = "$SPACE";
		ATTLs[74] = "$CHARS";
		ATTLs[75] = "COLOUR";
		ATTLs[76] = "COLPAT";
		ATTLs[77] = "COMCHA";
		ATTLs[78] = "$CSIZE";
		ATTLs[79] = "CPDATE";
		ATTLs[80] = "CSCALE";
		ATTLs[81] = "CONDTN";
		ATTLs[82] = "CONRAD";
		ATTLs[83] = "CONVIS";
		ATTLs[84] = "CURVEL";
		ATTLs[85] = "DATEND";
		ATTLs[86] = "DATSTA";
		ATTLs[87] = "DRVAL1";
		ATTLs[88] = "DRVAL2";
		ATTLs[89] = "DUNITS";
		ATTLs[90] = "ELEVAT";
		ATTLs[91] = "ESTRNG";
		ATTLs[92] = "EXCLIT";
		ATTLs[93] = "EXPSOU";
		ATTLs[94] = "FUNCTN";
		ATTLs[95] = "HEIGHT";
		ATTLs[96] = "HUNITS";
		ATTLs[97] = "HORACC";
		ATTLs[98] = "HORCLR";
		ATTLs[99] = "HORLEN";
		ATTLs[100] = "HORWID";
		ATTLs[101] = "ICEFAC";
		ATTLs[102] = "INFORM";
		ATTLs[103] = "JRSDTN";
		ATTLs[104] = "$JUSTH";
		ATTLs[105] = "$JUSTV";
		ATTLs[106] = "LIFCAP";
		ATTLs[107] = "LITCHR";
		ATTLs[108] = "LITVIS";
		ATTLs[109] = "MARSYS";
		ATTLs[110] = "MLTYLT";
		ATTLs[111] = "NATION";
		ATTLs[112] = "NATCON";
		ATTLs[113] = "NATSUR";
		ATTLs[114] = "NATQUA";
		ATTLs[115] = "NMDATE";
		ATTLs[116] = "OBJNAM";
		ATTLs[117] = "ORIENT";
		ATTLs[118] = "PEREND";
		ATTLs[119] = "PERSTA";
		ATTLs[120] = "PICREP";
		ATTLs[121] = "PILDST";
		ATTLs[122] = "PRCTRY";
		ATTLs[123] = "PRODCT";
		ATTLs[124] = "PUBREF";
		ATTLs[125] = "QUASOU";
		ATTLs[126] = "RADWAL";
		ATTLs[127] = "RADIUS";
		ATTLs[128] = "RECDAT";
		ATTLs[129] = "RECIND";
		ATTLs[130] = "RYRMGV";
		ATTLs[131] = "RESTRN";
		ATTLs[132] = "SCAMAX";
		ATTLs[133] = "SCAMIN";
		ATTLs[134] = "SCVAL1";
		ATTLs[135] = "SCVAL2";
		ATTLs[136] = "SECTR1";
		ATTLs[137] = "SECTR2";
		ATTLs[138] = "SHIPAM";
		ATTLs[139] = "SIGFRQ";
		ATTLs[140] = "SIGGEN";
		ATTLs[141] = "SIGGRP";
		ATTLs[142] = "SIGPER";
		ATTLs[143] = "SIGSEQ";
		ATTLs[144] = "SOUACC";
		ATTLs[145] = "SDISMX";
		ATTLs[146] = "SDISMN";
		ATTLs[147] = "SORDAT";
		ATTLs[148] = "SORIND";
		ATTLs[149] = "STATUS";
		ATTLs[150] = "SURATH";
		ATTLs[151] = "SUREND";
		ATTLs[152] = "SURSTA";
		ATTLs[153] = "SURTYP";
		ATTLs[154] = "$SCALE";
		ATTLs[155] = "$SCODE";
		ATTLs[156] = "TECSOU";
		ATTLs[157] = "$TXSTR";
		ATTLs[158] = "TXTDSC";
		ATTLs[159] = "TS_TSP";
		ATTLs[160] = "TS_TSV";
		ATTLs[161] = "T_ACWL";
		ATTLs[162] = "T_HWLW";
		ATTLs[163] = "T_MTOD";
		ATTLs[164] = "T_THDF";
		ATTLs[165] = "T_TINT";
		ATTLs[166] = "T_TSVL";
		ATTLs[167] = "T_VAHC";
		ATTLs[168] = "TIMEND";
		ATTLs[169] = "TIMSTA";
		ATTLs[170] = "$TINTS";
		ATTLs[171] = "TOPSHP";
		ATTLs[172] = "TRAFIC";
		ATTLs[173] = "VALACM";
		ATTLs[174] = "VALDCO";
		ATTLs[175] = "VALLMA";
		ATTLs[176] = "VALMAG";
		ATTLs[177] = "VALMXR";
		ATTLs[178] = "VALNMR";
		ATTLs[179] = "VALSOU";
		ATTLs[180] = "VERACC";
		ATTLs[181] = "VERCLR";
		ATTLs[182] = "VERCCL";
		ATTLs[183] = "VERCOP";
		ATTLs[184] = "VERCSA";
		ATTLs[185] = "VERDAT";
		ATTLs[186] = "VERLEN";
		ATTLs[187] = "WATLEV";
		ATTLs[188] = "CAT_TS";
		ATTLs[189] = "PUNITS";
		ATTLs[300] = "NINFOM";
		ATTLs[301] = "NOBJNM";
		ATTLs[302] = "NPLDST";
		ATTLs[303] = "$NTXST";
		ATTLs[304] = "NTXTDS";
		ATTLs[400] = "HORDAT";
		ATTLs[401] = "POSACC";
		ATTLs[402] = "QUAPOS";
		// noaa
		ATTLs[1041] = "dbkyid";
		ATTLs[1117] = "userid";
		ATTLs[1118] = "remrks";
		ATTLs[1119] = "recomd";
		ATTLs[1220] = "updtim";
		ATTLs[1305] = "obstim";
		ATTLs[1306] = "obsdpt";
		ATTLs[1307] = "tidajd";
		ATTLs[1308] = "tidfil";
		ATTLs[2000] = "descrp";
		ATTLs[2001] = "asgnmt";
		ATTLs[2002] = "prmsec";
		ATTLs[2003] = "images";
		ATTLs[2004] = "onotes";
		ATTLs[2005] = "sftype";
		ATTLs[2006] = "keywrd";
		ATTLs[2007] = "acqsts";
		ATTLs[2008] = "cnthgt";
		ATTLs[2009] = "invreq";
		ATTLs[2010] = "prkyid";
		ATTLs[2011] = "hsdrec";

		return ATTLs;
	}

	const std::map<uint16_t, std::string> S57Dicts::ATTLs = S57Dicts::init_ATTLs();

	bool S57Dicts::is_valid_ATTL( uint16_t value )
	{
		std::map<uint16_t, std::string>::const_iterator it_begin = S57Dicts::ATTLs.begin();
		std::map<uint16_t, std::string>::const_iterator it_end = S57Dicts::ATTLs.end();
		for(std::map<uint16_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// ATTLname

	std::map<uint16_t, std::string> S57Dicts::init_ATTLnames()
	{
		std::map<uint16_t, std::string> ATTLnames;

		ATTLnames[1] = "Agency responsible for production";
		ATTLnames[2] = "Beacon shape";
		ATTLnames[3] = "Building shape";
		ATTLnames[4] = "Buoy shape";
		ATTLnames[5] = "Buried depth";
		ATTLnames[6] = "Call sign";
		ATTLnames[7] = "Category of airport/airfield";
		ATTLnames[8] = "Category of anchorage";
		ATTLnames[9] = "Category of bridge";
		ATTLnames[10] = "Category of built-up area";
		ATTLnames[11] = "Category of cable";
		ATTLnames[12] = "Category of canal";
		ATTLnames[13] = "Category of cardinal mark";
		ATTLnames[14] = "Category of checkpoint";
		ATTLnames[15] = "Category of coastline";
		ATTLnames[16] = "Category of control point";
		ATTLnames[17] = "Category of conveyor";
		ATTLnames[18] = "Category of coverage";
		ATTLnames[19] = "Category of crane";
		ATTLnames[20] = "Category of dam";
		ATTLnames[21] = "Category of distance mark";
		ATTLnames[22] = "Category of dock";
		ATTLnames[23] = "Category of dumping ground";
		ATTLnames[24] = "Category of  fence/wall";
		ATTLnames[25] = "Category of ferry";
		ATTLnames[26] = "Category of  fishing  facility";
		ATTLnames[27] = "Category of  fog signal";
		ATTLnames[28] = "Category of  fortified structure";
		ATTLnames[29] = "Category of gate";
		ATTLnames[30] = "Category of harbour facility";
		ATTLnames[31] = "Category of hulk";
		ATTLnames[32] = "Category of  ice";
		ATTLnames[33] = "Category of installation buoy";
		ATTLnames[34] = "Category of land region";
		ATTLnames[35] = "Category of landmark";
		ATTLnames[36] = "Category of lateral mark";
		ATTLnames[37] = "Category of light";
		ATTLnames[38] = "Category of marine farm/culture";
		ATTLnames[39] = "Category of military practice area";
		ATTLnames[40] = "Category of mooring/warping facility";
		ATTLnames[41] = "Category of navigation line";
		ATTLnames[42] = "Category of obstruction";
		ATTLnames[43] = "Category of offshore platform";
		ATTLnames[44] = "Category of oil barrier";
		ATTLnames[45] = "Category of pile";
		ATTLnames[46] = "Category of pilot boarding place";
		ATTLnames[47] = "Category of pipeline / pipe";
		ATTLnames[48] = "Category of production area";
		ATTLnames[49] = "Category of pylon";
		ATTLnames[50] = "Category of quality of data";
		ATTLnames[51] = "Category of radar station";
		ATTLnames[52] = "Category of radar transponder beacon";
		ATTLnames[53] = "Category of radio station";
		ATTLnames[54] = "Category of recommended track";
		ATTLnames[55] = "Category of rescue station";
		ATTLnames[56] = "Category of restricted area";
		ATTLnames[57] = "Category of road";
		ATTLnames[58] = "Category of runway";
		ATTLnames[59] = "Category of sea area";
		ATTLnames[60] = "Category of shoreline construction";
		ATTLnames[61] = "Category of signal station, traffic";
		ATTLnames[62] = "Category of signal station, warning";
		ATTLnames[63] = "Category of silo/tank";
		ATTLnames[64] = "Category of slope";
		ATTLnames[65] = "Category of small craft facility";
		ATTLnames[66] = "Category of special purpose mark";
		ATTLnames[67] = "Category of Traffic Separation Scheme";
		ATTLnames[68] = "Category of vegetation";
		ATTLnames[69] = "Category of water turbulence";
		ATTLnames[70] = "Category of weed/kelp";
		ATTLnames[71] = "Category of wreck";
		ATTLnames[72] = "Category of zone of confidence data";
		ATTLnames[73] = "Character spacing";
		ATTLnames[74] = "Character specification";
		ATTLnames[75] = "Colour";
		ATTLnames[76] = "Colour pattern";
		ATTLnames[77] = "Communication channel";
		ATTLnames[78] = "Compass size";
		ATTLnames[79] = "Compilation date";
		ATTLnames[80] = "Compilation scale";
		ATTLnames[81] = "Condition";
		ATTLnames[82] = "Conspicuous, Radar";
		ATTLnames[83] = "Conspicuous, visual";
		ATTLnames[84] = "Current velocity";
		ATTLnames[85] = "Date end";
		ATTLnames[86] = "Date start";
		ATTLnames[87] = "Depth range value 1";
		ATTLnames[88] = "Depth range value 2";
		ATTLnames[89] = "Depth units";
		ATTLnames[90] = "Elevation";
		ATTLnames[91] = "Estimated range of transmission";
		ATTLnames[92] = "Exhibition condition of light";
		ATTLnames[93] = "Exposition of sounding";
		ATTLnames[94] = "Function";
		ATTLnames[95] = "Height";
		ATTLnames[96] = "Height/length units";
		ATTLnames[97] = "Horizontal accuracy";
		ATTLnames[98] = "Horizontal clearance";
		ATTLnames[99] = "Horizontal length";
		ATTLnames[100] = "Horizontal width";
		ATTLnames[101] = "Ice factor";
		ATTLnames[102] = "Information";
		ATTLnames[103] = "Jurisdiction";
		ATTLnames[104] = "Justification - horizontal";
		ATTLnames[105] = "Justification - vertical";
		ATTLnames[106] = "Lifting capacity";
		ATTLnames[107] = "Light characteristic";
		ATTLnames[108] = "Light visibility";
		ATTLnames[109] = "Marks navigational - System of";
		ATTLnames[110] = "Multiplicity of lights";
		ATTLnames[111] = "Nationality";
		ATTLnames[112] = "Nature of construction";
		ATTLnames[113] = "Nature of surface";
		ATTLnames[114] = "Nature of surface - qualifying terms";
		ATTLnames[115] = "Notice to Mariners date";
		ATTLnames[116] = "Object name";
		ATTLnames[117] = "Orientation";
		ATTLnames[118] = "Periodic date end";
		ATTLnames[119] = "Periodic date start";
		ATTLnames[120] = "Pictorial representation";
		ATTLnames[121] = "Pilot district";
		ATTLnames[122] = "Producing country";
		ATTLnames[123] = "Product";
		ATTLnames[124] = "Publication reference";
		ATTLnames[125] = "Quality of sounding measurement";
		ATTLnames[126] = "Radar wave length";
		ATTLnames[127] = "Radius";
		ATTLnames[128] = "Recording date";
		ATTLnames[129] = "Recording indication";
		ATTLnames[130] = "Reference year for magnetic variation";
		ATTLnames[131] = "Restriction";
		ATTLnames[132] = "Scale maximum";
		ATTLnames[133] = "Scale minimum";
		ATTLnames[134] = "Scale value one";
		ATTLnames[135] = "Scale value two";
		ATTLnames[136] = "Sector limit one";
		ATTLnames[137] = "Sector limit two";
		ATTLnames[138] = "Shift parameters";
		ATTLnames[139] = "Signal frequency";
		ATTLnames[140] = "Signal generation";
		ATTLnames[141] = "Signal group";
		ATTLnames[142] = "Signal period";
		ATTLnames[143] = "Signal sequence";
		ATTLnames[144] = "Sounding accuracy";
		ATTLnames[145] = "Sounding distance - maximum";
		ATTLnames[146] = "Sounding distance - minimum";
		ATTLnames[147] = "Source date";
		ATTLnames[148] = "Source indication";
		ATTLnames[149] = "Status";
		ATTLnames[150] = "Survey authority";
		ATTLnames[151] = "Survey date - end";
		ATTLnames[152] = "Survey date - start";
		ATTLnames[153] = "Survey type";
		ATTLnames[154] = "Symbol scaling factor";
		ATTLnames[155] = "Symbolization code";
		ATTLnames[156] = "Technique of sounding measurement";
		ATTLnames[157] = "Text string";
		ATTLnames[158] = "Textual description";
		ATTLnames[159] = "Tidal stream - panel values";
		ATTLnames[160] = "Tidal stream, current - time series values";
		ATTLnames[161] = "Tide - accuracy of water level";
		ATTLnames[162] = "Tide - high and low water values";
		ATTLnames[163] = "Tide - method of tidal prediction";
		ATTLnames[164] = "Tide - time and height differences";
		ATTLnames[165] = "Tide, current - time interval of values";
		ATTLnames[166] = "Tide - time series values";
		ATTLnames[167] = "Tide - value of harmonic constituents";
		ATTLnames[168] = "Time end";
		ATTLnames[169] = "Time start";
		ATTLnames[170] = "Tint";
		ATTLnames[171] = "Topmark/daymark shape";
		ATTLnames[172] = "Traffic flow";
		ATTLnames[173] = "Value of annual change in magnetic variation";
		ATTLnames[174] = "Value of depth contour";
		ATTLnames[175] = "Value of local magnetic anomaly";
		ATTLnames[176] = "Value of magnetic variation";
		ATTLnames[177] = "Value of maximum range";
		ATTLnames[178] = "Value of nominal range";
		ATTLnames[179] = "Value of sounding";
		ATTLnames[180] = "Vertical accuracy";
		ATTLnames[181] = "Vertical clearance";
		ATTLnames[182] = "Vertical clearance, closed";
		ATTLnames[183] = "Vertical clearance, open";
		ATTLnames[184] = "Vertical clearance, safe";
		ATTLnames[185] = "Vertical datum";
		ATTLnames[186] = "Vertical length";
		ATTLnames[187] = "Water level effect";
		ATTLnames[188] = "Category of Tidal stream";
		ATTLnames[189] = "Positional accuracy units";
		ATTLnames[300] = "Information in national language";
		ATTLnames[301] = "Object name in national language";
		ATTLnames[302] = "Pilot district in national language";
		ATTLnames[303] = "Text string in national language";
		ATTLnames[304] = "Textual description in national language";
		ATTLnames[400] = "Horizontal datum";
		ATTLnames[401] = "Positional Accuracy";
		ATTLnames[402] = "Quality of position";
		// noaa
		ATTLnames[1041] = "Database Key ID";
		ATTLnames[1117] = "Unique ID";
		ATTLnames[1118] = "Remarks";
		ATTLnames[1119] = "Recommendation";
		ATTLnames[1220] = "Update time";
		ATTLnames[1305] = "Observed time";
		ATTLnames[1306] = "Observed depth";
		ATTLnames[1307] = "Tidal adjustment";
		ATTLnames[1308] = "Tide correction";
		ATTLnames[2000] = "Description";
		ATTLnames[2001] = "Assignment flag";
		ATTLnames[2002] = "Status-Primary/Secondary flag";
		ATTLnames[2003] = "Images";
		ATTLnames[2004] = "Office Notes";
		ATTLnames[2005] = "Special Feature Type";
		ATTLnames[2006] = "Keyword";
		ATTLnames[2007] = "Acquisition Status";
		ATTLnames[2008] = "Contact Height";
		ATTLnames[2009] = "Investigation Requirements";
		ATTLnames[2010] = "Primary Key ID";
		ATTLnames[2011] = "HSD Charting Recommendation";

		return ATTLnames;
	}

	const std::map<uint16_t, std::string> S57Dicts::ATTLnames = S57Dicts::init_ATTLnames();

	bool S57Dicts::is_valid_ATTLname( uint16_t value )
	{
		std::map<uint16_t, std::string>::const_iterator it_begin = S57Dicts::ATTLnames.begin();
		std::map<uint16_t, std::string>::const_iterator it_end = S57Dicts::ATTLnames.end();
		for(std::map<uint16_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// RIND

	std::map<uint8_t, std::string> S57Dicts::init_RINDs()
	{
		std::map<uint8_t, std::string> RINDs;

		RINDs[1] = "Master";
		RINDs[2] = "Slave";
		RINDs[3] = "Peer";

		return RINDs;
	}

	const std::map<uint8_t, std::string> S57Dicts::RINDs = S57Dicts::init_RINDs();

	bool S57Dicts::is_valid_RIND( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::RINDs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::RINDs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// ORNT

	std::map<uint8_t, std::string> S57Dicts::init_ORNTs()
	{
		std::map<uint8_t, std::string> ORNTs;

		ORNTs[1] = "Forward";
		ORNTs[2] = "Reverse";
		ORNTs[255] = "NULL";

		return ORNTs;
	}

	const std::map<uint8_t, std::string> S57Dicts::ORNTs = S57Dicts::init_ORNTs();

	bool S57Dicts::is_valid_ORNT( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::ORNTs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::ORNTs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// USAG

	std::map<uint8_t, std::string> S57Dicts::init_USAGs()
	{
		std::map<uint8_t, std::string> USAGs;

		USAGs[1] = "Exterior";
		USAGs[2] = "Interior";
		USAGs[3] = "Exterior boundary truncated by the data limit";
		USAGs[255] = "NULL";

		return USAGs;
	}

	const std::map<uint8_t, std::string> S57Dicts::USAGs = S57Dicts::init_USAGs();

	bool S57Dicts::is_valid_USAG( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::USAGs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::USAGs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// MASK

	std::map<uint8_t, std::string> S57Dicts::init_MASKs()
	{
		std::map<uint8_t, std::string> MASKs;

		MASKs[1] = "Mask";
		MASKs[2] = "Show";
		MASKs[255] = "NULL";

		return MASKs;
	}

	const std::map<uint8_t, std::string> S57Dicts::MASKs = S57Dicts::init_MASKs();

	bool S57Dicts::is_valid_MASK( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::MASKs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::MASKs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// TOPI

	std::map<uint8_t, std::string> S57Dicts::init_TOPIs()
	{
		std::map<uint8_t, std::string> TOPIs;

		TOPIs[1] = "Beginning Node";
		TOPIs[2] = "End Node";
		TOPIs[3] = "Left Face";
		TOPIs[4] = "Right Face";
		TOPIs[5] = "Containing Face";
		TOPIs[255] = "NULL";

		return TOPIs;
	}

	const std::map<uint8_t, std::string> S57Dicts::TOPIs = S57Dicts::init_TOPIs();

	bool S57Dicts::is_valid_TOPI( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = S57Dicts::TOPIs.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = S57Dicts::TOPIs.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

}  // hydroffice namespace