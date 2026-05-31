%---------------------------------------------------------------%
%                 ME342 - DYNAMICS & CONTROL II                 %
%                  MATLAB SERIAL COMMUNICATION                  %
%                                                               %
%  This script allows reading and plotting the data printed to  %
%  Arduino through serial communication. Variables you want to  %
%  plot must be printed in tab-delimited format in Arduino.     %
%---------------------------------------------------------------%
clear; clc; close all; delete(instrfind);

%% Creating Serial Object and Establishing Connection to Arduino
port = 'COM5';  % found in Arduino IDE under Tools >> Port menu
baud = 9600;  % must be the same as Arduino's serial baudrate
arduino = serial(port,'BaudRate',baud);

try fopen(arduino);
catch
    fclose(instrfind);
    error(['Make sure you select the correct port or ',...
           'close Arduino IDE serial monitor if open.']);
end

%% Reading and Formatting the Incoming Serial Data from Arduino
t_max = 2;     % amount of time in seconds to read data
adc_res = 1023;
i = 0; tic; 
data = zeros(1e5,3);

while toc <= t_max
    try
        x = fscanf(arduino,'%f');
        i = i+1;
        data(i,:) = x;
    catch
    end
end

data = data(1:i-1,:);
fclose(arduino);

%% Scaling the Time to Start at Zero and Plotting the Results
T = (data(:,1) - data(1,1)) * 1e-6;  % time in seconds
V = data(:,2);
P = wrapTo360(data(:,3)*330/adc_res);

% if MODE == 1, save('Estimation','T','V','P'); end
% if MODE == 2, save('Validation','T','V','P'); end

time = linspace(0,2,size(data,1));
figure;
grid minor;
hold on;
plot(time,data(:,1)); %ref
plot(time,data(:,3)); %real
plot(time,data(:,2)); %error
legend('reference','real','error');

% figure;
% plot(T,V);
% grid minor;
% xlabel('time (s)');
% ylabel('voltage (V)');
% 
% figure;
% plot(T,P);
% grid minor;
% xlabel('time (s)');
% ylabel('Position (deg)');