#include <iostream>

void decodeNmeaGNGGA(const char* nmea) {
	const char* ptr = nmea;
	const char* part[14];
	int count = 0;
	char output[32] = {}; // buffer
	char* outPtr = output;

	part[count++] = ptr;
	while (*ptr && count < 14) {
		if (*ptr == ',') {
			part[count++] = ptr + 1;
		}
		ptr++;
	}

	if (count < 14) {
		std::cout << "Invalid GGA" << std::endl;
		return;
	}

	// Time format: HHMMSS.sss -> HH:MM:SS
	*outPtr++ = part[1][0];
	*outPtr++ = part[1][1];
	*outPtr++ = ':';
	*outPtr++ = part[1][2];
	*outPtr++ = part[1][3];
	*outPtr++ = ':';
	*outPtr++ = part[1][4];
	*outPtr++ = part[1][5];
	*outPtr++ = '	';

	// Latitude format: DDMM.mmmm,N/S -> DD.dddddN/S
	if (part[2][0] != '0') *outPtr++ = part[2][0];
	*outPtr++ = part[2][1];
	int frac = (((part[2][2] - '0') * 10 + (part[2][3] - '0')) * 10000 + (part[2][5] - '0') * 1000 + (part[2][6] - '0') * 100 + (part[2][7] - '0') * 10) / 60;
	*outPtr++ = '.';
	*outPtr++ = frac / 1000 + '0';
	*outPtr++ = frac / 100 % 10 + '0';
	*outPtr++ = frac / 10 % 10 + '0';
	*outPtr++ = frac % 10 + '0';
	*outPtr++ = part[3][0];
	*outPtr++ = '	';

	// Longitude format: DDDMM.mmmm,E/W -> ±DDD.dddddE/W
	if (part[5][0] == 'W') *outPtr++ = '-';
	if (part[4][0] != '0') *outPtr++ = part[4][0];
	if (part[4][1] != '0') *outPtr++ = part[4][1];
	*outPtr++ = part[4][2];
	frac = (((part[4][3] - '0') * 10 + (part[4][4] - '0')) * 10000 + (part[4][6] - '0') * 1000 + (part[4][7] - '0') * 100 + (part[4][8] - '0') * 10) / 60;
	*outPtr++ = '.';
	*outPtr++ = frac / 1000 + '0';
	*outPtr++ = frac / 100 % 10 + '0';
	*outPtr++ = frac / 10 % 10 + '0';
	*outPtr++ = frac % 10 + '0';
	*outPtr++ = part[5][0];
	*outPtr = '\0';

	std::cout << output << std::endl;
}

void decodeNmeaGPRMC(const char* nmea) {
	const char* ptr = nmea;
	const char* part[12];
	int count = 0;
	char output[32] = {}; // buffer
	char* outPtr = output;

	part[count++] = ptr;
	while (*ptr && count < 12) {
		if (*ptr == ',') {
			part[count++] = ptr + 1;
		}
		ptr++;
	}

	if (count < 12) {
		std::cout << "Invalid RMC" << std::endl;
		return;
	}

	// Time format: HHMMSS.sss -> HH:MM:SS
	*outPtr++ = part[1][0];
	*outPtr++ = part[1][1];
	*outPtr++ = ':';
	*outPtr++ = part[1][2];
	*outPtr++ = part[1][3];
	*outPtr++ = ':';
	*outPtr++ = part[1][4];
	*outPtr++ = part[1][5];
	*outPtr++ = '	';

	// Latitude format: DDMM.mmmm,N/S -> DD.dddddN/S
	if (part[3][0] != '0') *outPtr++ = part[3][0];
	*outPtr++ = part[3][1];
	int frac = (((part[3][2] - '0') * 10 + (part[3][3] - '0')) * 10000 + (part[3][5] - '0') * 1000 + (part[3][6] - '0') * 100 + (part[3][7] - '0') * 10) / 60;
	*outPtr++ = '.';
	*outPtr++ = frac / 1000 + '0';
	*outPtr++ = frac / 100 % 10 + '0';
	*outPtr++ = frac / 10 % 10 + '0';
	*outPtr++ = frac % 10 + '0';
	*outPtr++ = part[4][0];
	*outPtr++ = '	';

	// Longitude format: DDDMM.mmmm,E/W -> ±DDD.dddddE/W
	if (part[6][0] == 'W') *outPtr++ = '-';
	if (part[5][0] != '0') *outPtr++ = part[5][0];
	if (part[5][1] != '0') *outPtr++ = part[5][1];
	*outPtr++ = part[5][2];
	frac = (((part[5][3] - '0') * 10 + (part[5][4] - '0')) * 10000 + (part[5][6] - '0') * 1000 + (part[5][7] - '0') * 100 + (part[5][8] - '0') * 10) / 60;
	*outPtr++ = '.';
	*outPtr++ = frac / 1000 + '0';
	*outPtr++ = frac / 100 % 10 + '0';
	*outPtr++ = frac / 10 % 10 + '0';
	*outPtr++ = frac % 10 + '0';
	*outPtr++ = part[6][0];
	*outPtr = '\0';

	std::cout << output << std::endl;
}


int main()
{
	char input1[] = "$GPRMC,102530.000,A,5123.421,N,01654.233,E,12.4,84.1,190125,,,A*6C";
	std::cout << input1 << std::endl;
	decodeNmeaGPRMC(input1);

	char input2[] = "$GPRMC,142015.500,A,4042.123,N,07400.987,W,8.9,272.5,190125,,,A*73";
	std::cout << input2 << std::endl;
	decodeNmeaGPRMC(input2);

	char input3[] = "$GPRMC,223501.200,V,5301.555,N,00212.444,W,0.0,0.0,190125,,,N*4B";
	std::cout << input3 << std::endl;
	decodeNmeaGPRMC(input3);

	char input4[] = "$GPRMC,063015.750,A,3459.912,S,05824.551,W,22.1,130.4,190125,,,A*52";
	std::cout << input4 << std::endl;
	decodeNmeaGPRMC(input4);

	char input5[] = "$GPRMC185";
	std::cout << input5 << std::endl;
	decodeNmeaGPRMC(input5);

	char input6[] = "$GNGGA,072446.00,3130.5226316,N,12024.0937010,E,4,27,0.5,31.924,M,0.000,M,2.0,*44";
	std::cout << input6 << std::endl;
	decodeNmeaGNGGA(input6);

	char input7[] = "$GNGGA,103522.00,5231.771231,N,01324.221441,E,1,08,1.2,50.123,M,0.000,M,1.0,*65";
	std::cout << input7 << std::endl;
	decodeNmeaGNGGA(input7);

	char input8[] = "$GNGGA,083015.00,0.000,M,1.0,*33";
	std::cout << input8 << std::endl;
	decodeNmeaGNGGA(input8);

	char input9[] = "$GNGGA,195955.00,3745.221199,N,12227.441002,W,1,09,0.7,10.222,M,0.000,M,1.0,*5C";
	std::cout << input9 << std::endl;
	decodeNmeaGNGGA(input9);

	char input10[] = "$GNGGA,233059.00,3500.661234,N,13545.112389,E,4,15,0.5,22.552,M,0.000,M,1.0,*71";
	std::cout << input10 << std::endl;
	decodeNmeaGNGGA(input10);

}
