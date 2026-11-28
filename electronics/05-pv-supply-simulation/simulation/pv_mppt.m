Voc = 36; Isc = 8; Ns = 60; a = 1.3; Vt = 0.02585;
I0 = Isc / (exp(Voc / (a * Ns * Vt)) - 1);
N = 400; V = 20; dV = 0.2; Pprev = 0;
Vh = zeros(1, N); Ph = zeros(1, N);
for k = 1:N
    G = 1.0;
    if k > 200, G = 0.6; end
    I = max(0, G * Isc - I0 * (exp(V / (a * Ns * Vt)) - 1));
    P = V * I;
    if P < Pprev, dV = -dV; end
    Pprev = P;
    Vh(k) = V; Ph(k) = P;
    V = min(max(V + dV, 0), Voc);
end
subplot(2,1,1); plot(Vh); ylabel('PV voltage (V)'); grid on;
subplot(2,1,2); plot(Ph); ylabel('PV power (W)'); xlabel('step'); grid on;
