#include <iostream>

void decodeNmea(const char* nmea) {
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
	decodeNmea(input1);

	char input2[] = "$GPRMC,142015.500,A,4042.123,N,07400.987,W,8.9,272.5,190125,,,A*73";
	std::cout << input2 << std::endl;
	decodeNmea(input2);

	char input3[] = "$GPRMC,223501.200,V,5301.555,N,00212.444,W,0.0,0.0,190125,,,N*4B";
	std::cout << input3 << std::endl;
	decodeNmea(input3);

	char input4[] = "$GPRMC,063015.750,A,3459.912,S,05824.551,W,22.1,130.4,190125,,,A*52";
	std::cout << input4 << std::endl;
	decodeNmea(input4);

	char input5[] = "$GPRMC,185923.380,A,3555.200,N,13944.800,E,55.6,45.3,190125,,,A*79";
	std::cout << input5 << std::endl;
	decodeNmea(input5);

}
