#ifndef CABECERA_H_INCLUDED
#define CABECERA_H_INCLUDED

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <string>
#include <algorithm>
#include <iomanip>

// Constantes Físicas
const double PI = 3.14159265358979323846;
const double V_SON = 340.0; // m/s

// --- CLASE VECTOR ---
class vector3d {
public:
    double x, y, z;
    vector3d(double _x=0, double _y=0, double _z=0) : x(_x), y(_y), z(_z) {}
    vector3d operator+(const vector3d& v) const { return vector3d(x+v.x, y+v.y, z+v.z); }
    vector3d operator-(const vector3d& v) const { return vector3d(x-v.x, y-v.y, z-v.z); }
    vector3d operator*(double f) const { return vector3d(x*f, y*f, z*f); }
    vector3d operator/(double f) const { return vector3d(x/f, y/f, z/f); }
    double operator*(const vector3d& v) const { return x*v.x + y*v.y + z*v.z; }
    vector3d operator/(const vector3d& v) const { // Producto Cruz
        return vector3d(y*v.z - z*v.y, -x*v.z + z*v.x, x*v.y - y*v.x);
    }
    double Module() const { return sqrt(x*x + y*y + z*z); }
    vector3d Normalize() const {
        double m = Module();
        if(m > 1e-9) return (*this)/m;
        return vector3d(0,0,0);
    }
};

typedef vector3d point;

// --- CLASE TRIANGLE ---
class triangle {
public:
    int ID;
    int PlaneID;
    point p0, p1, p2;
    point centroide;
    vector3d normal;
    double area;

    void CalculateProperties(int id, int planeId) {
        ID = id;
        PlaneID = planeId;
        centroide = (p0 + p1 + p2) / 3.0;
        vector3d v1 = p1 - p0;
        vector3d v2 = p2 - p0;
        vector3d cross = v1 / v2;
        area = 0.5 * cross.Module();
        normal = cross.Normalize();

        if ((normal * centroide) > 0) {
            normal = normal * -1.0;
        }
    }
};

// --- CLASE PLANE ---
class plane {
public:
    std::vector<point> p;
    std::vector<triangle> t;
    vector3d n;

    void NewPoints(int N) { p.resize(N); }

    void GenerateTriangles(int planeIdx, int& globalTriCounter) {
        t.clear();
        if (p.size() < 3) return;
        for (size_t i = 1; i < p.size() - 1; ++i) {
            triangle tri;
            tri.p0 = p[0]; tri.p1 = p[i]; tri.p2 = p[i+1];
            tri.CalculateProperties(globalTriCounter++, planeIdx);
            t.push_back(tri);
        }
        if (!t.empty()) n = t[0].normal;
    }
};

// --- CLASE RECEPTOR ---
class receptor {
public:
    point p;
    double ReceptionRadius;
    std::vector<double> eR;

    receptor() : ReceptionRadius(0.5) {}

    void createTimeSamples(int durSim) {
        eR.assign(durSim + 1, 0.0);
    }

    void guardarArchivo(std::string rutaCompleta) {
        std::ofstream archivo(rutaCompleta.c_str());
        if(archivo.is_open()) {
            archivo << "Energia\n";
            archivo << std::fixed << std::setprecision(10);
            for (double val : eR) archivo << val << "\n";
            archivo.close();
        } else {
            std::cout << " [ERROR] No se pudo escribir en: " << rutaCompleta << std::endl;
        }
    }
};

// --- CLASE DIFFUSE SYSTEM ---
class DiffuseSystem {
public:
    std::vector<triangle*> allTriangles;
    std::vector<double> matDistancia;
    std::vector<int>    matTiempo;
    std::vector<double> matPorcentaje;
    std::vector<std::vector<double> > mE;

    int numTriangulos;
    int maxTiempoMs;

    void Init(const std::vector<plane>& planes, int maxTime) {
        maxTiempoMs = maxTime;
        allTriangles.clear();
        for (const auto& pl : planes) {
            for (const auto& tri : pl.t) {
                allTriangles.push_back(const_cast<triangle*>(&tri));
            }
        }
        std::sort(allTriangles.begin(), allTriangles.end(),
                  [](triangle* a, triangle* b) { return a->ID < b->ID; });

        numTriangulos = allTriangles.size();
        matDistancia.assign(numTriangulos * numTriangulos, 0.0);
        matTiempo.assign(numTriangulos * numTriangulos, 0);
        matPorcentaje.assign(numTriangulos * numTriangulos, 0.0);
        mE.assign(numTriangulos, std::vector<double>(maxTime + 1, 0.0));
    }

    void CalculateMatrices() {
        for (int i = 0; i < numTriangulos; ++i) {
            double totalSolidFactor = 0;
            for (int j = 0; j < numTriangulos; ++j) {
                if (i == j) continue;
                if (allTriangles[i]->PlaneID == allTriangles[j]->PlaneID) continue;

                double dist = (allTriangles[j]->centroide - allTriangles[i]->centroide).Module();
                matDistancia[i * numTriangulos + j] = dist;

                int flightTime = (int)((dist / V_SON) * 1000.0);
                matTiempo[i * numTriangulos + j] = flightTime;

                vector3d dir = (allTriangles[j]->centroide - allTriangles[i]->centroide).Normalize();
                double cosTi = allTriangles[i]->normal * dir;
                double cosTj = (allTriangles[j]->normal * dir) * -1.0;

                if (cosTi > 0 && cosTj > 0) {
                    double factor = (allTriangles[j]->area * cosTi * cosTj) / (dist * dist + 0.01);
                    matPorcentaje[i * numTriangulos + j] = factor;
                    totalSolidFactor += factor;
                }
            }
            if (totalSolidFactor > 1.0) {
                for (int j = 0; j < numTriangulos; ++j) {
                    matPorcentaje[i * numTriangulos + j] /= totalSolidFactor;
                }
            }
        }
    }

    void RunSimulation(double alfa, receptor& rec) {
        double areaReceptor = PI * rec.ReceptionRadius * rec.ReceptionRadius;

        for (int t = 0; t < maxTiempoMs; ++t) {
            for (int i = 0; i < numTriangulos; ++i) {
                double energiaActual = mE[i][t];
                if (energiaActual <= 1e-12) continue;

                // --- 1. ENVIAR AL RECEPTOR (DESACTIVADO POR PETICION DEL USUARIO) ---

                vector3d vecRec = rec.p - allTriangles[i]->centroide;
                double distRec = vecRec.Module();
                vector3d dirRec = vecRec.Normalize();
                double cosTheta = allTriangles[i]->normal * dirRec;

                if (cosTheta > 0) {
                    int tVuelo = (int)((distRec / V_SON) * 1000.0);
                    int tLlegada = t + tVuelo;
                    if (tLlegada < maxTiempoMs) {
                        double factorSolido = (areaReceptor * cosTheta) / (distRec * distRec + 0.01);
                        if (factorSolido > 1.0) factorSolido = 1.0;
                        rec.eR[tLlegada] += energiaActual * factorSolido;
                    }
                }


                // 2. REBOTAR A OTRAS PAREDES (Esto sigue activo para que la energía circule)
                double energiaResidual = energiaActual * (1.0 - alfa);
                for (int j = 0; j < numTriangulos; ++j) {
                    if (i == j) continue;
                    double pct = matPorcentaje[i * numTriangulos + j];
                    if (pct > 0) {
                        int tVuelo = matTiempo[i * numTriangulos + j];
                        int tLlegadaPared = t + tVuelo;
                        if (tLlegadaPared < maxTiempoMs) {
                            mE[j][tLlegadaPared] += energiaResidual * pct;
                        }
                    }
                }
            }
        }
    }

    void GuardarMatrices(std::string rutaBase) {
        std::ofstream fEner((rutaBase + "MatEnergia.txt").c_str());
        if(fEner.is_open()) {
            for(int i=0; i<numTriangulos; i++) {
                for(int t=0; t<maxTiempoMs; t++) {
                    double E = mE[i][t];
                    if (E == 0) fEner << "0\t";
                    else fEner << E << "\t";
                }
                fEner << "\n";
            }
            fEner.close();
        }
    }
};

// --- CLASE ROOM ---
class room {
public:
    std::vector<plane> p;
    DiffuseSystem diffSys;
    double maxd;

    void NewPlanes(int n) { p.resize(n); }
    void MaxDistance() { maxd = 100.0; }

    struct reflection {
        std::vector<point> r;
        int N;
    };

    std::vector<reflection> RayTracing(point origen, const std::vector<vector3d>& Rays, int maxRebotes, double energiaPorRayo, receptor& rec, double alfa, double delta) {
        std::vector<reflection> resultados(Rays.size());

        diffSys.Init(p, 1000);
        diffSys.CalculateMatrices();

        for (size_t i = 0; i < Rays.size(); ++i) {
            resultados[i].r.push_back(origen);
            vector3d dir = Rays[i];
            point pos = origen;
            double currentEnergy = energiaPorRayo;
            double distanciaAcumulada = 0;

            for (int rebote = 0; rebote < maxRebotes; ++rebote) {
                double minDist = 999999.0;
                int hitPlane = -1, hitTriLocal = -1;
                int hitTriGlobalID = -1;
                point hitPoint;

                // --- 1. VERIFICAR INTERSECCIÓN CON RECEPTOR ---
                double tSphereHit = -1.0;
                vector3d oc = pos - rec.p;
                double a = dir * dir;
                double b = 2.0 * (oc * dir);
                double c = (oc * oc) - (rec.ReceptionRadius * rec.ReceptionRadius);
                double discriminant = b*b - 4*a*c;

                if (discriminant > 0) {
                    double t = (-b - sqrt(discriminant)) / (2.0*a);
                    if (t > 0.001) tSphereHit = t;
                }

                // --- 2. VERIFICAR INTERSECCIÓN CON PAREDES ---
                for (size_t ip = 0; ip < p.size(); ++ip) {
                     for (size_t it = 0; it < p[ip].t.size(); ++it) {
                        vector3d v0 = p[ip].t[it].p0; vector3d v1 = p[ip].t[it].p1; vector3d v2 = p[ip].t[it].p2;
                        vector3d e1 = v1 - v0; vector3d e2 = v2 - v0;
                        vector3d h = dir / e2; double a = e1 * h;
                        if (a > -1e-6 && a < 1e-6) continue;
                        double f = 1.0/a; vector3d s = pos - v0; double u = f * (s * h);
                        if (u < 0.0 || u > 1.0) continue;
                        vector3d q = s / e1; double v = f * (dir * q);
                        if (v < 0.0 || u + v > 1.0) continue;
                        double t = f * (e2 * q);
                        if (t > 0.001 && t < minDist) {
                            minDist = t; hitPlane = ip; hitTriLocal = it;
                            hitTriGlobalID = p[ip].t[it].ID; hitPoint = pos + (dir * t);
                        }
                    }
                }

                // --- 3. LÓGICA DE IMPACTO AL RECEPTOR (MODIFICADO: SUMAR ENERGÍA) ---
                // Si chocamos con la esfera ANTES que con la pared (o no hay pared)
                if (tSphereHit > 0 && (tSphereHit < minDist || hitPlane == -1)) {
                     double distTotalImpacto = distanciaAcumulada + tSphereHit;
                     int tLlegada = (int)((distTotalImpacto / V_SON) * 1000.0);

                     // Reporte Consola
                     std::cout << "\n>>> IMPACTO! Rayo " << i << " (Rebote " << rebote << ") <<<" << std::endl;
                     std::cout << " - Tiempo: " << (double)tLlegada << " ms" << std::endl;
                     std::cout << " - Energia Entregada: " << currentEnergy << " J" << std::endl;

                     // SUMAR ENERGIA AL GRAFICO
                     if (tLlegada < 1000) {
                         rec.eR[tLlegada] += currentEnergy;
                     }
                }

                // --- 4. REBOTE EN PARED ---
                if (hitPlane != -1) {
                    resultados[i].r.push_back(hitPoint);
                    distanciaAcumulada += minDist;
                    int timeImpact = (int)((distanciaAcumulada / V_SON) * 1000.0);

                    double energiaReflejadaTotal = currentEnergy * (1.0 - alfa);
                    double energiaDifusa = energiaReflejadaTotal * delta;

                    if (timeImpact < 1000 && hitTriGlobalID >= 0) {
                        diffSys.mE[hitTriGlobalID][timeImpact] += energiaDifusa;
                    }

                    currentEnergy = energiaReflejadaTotal * (1.0 - delta);

                    vector3d N = p[hitPlane].t[hitTriLocal].normal;
                    if (dir * N > 0) N = N * -1.0;
                    dir = (dir - (N * (2.0 * (dir * N)))).Normalize();
                    pos = hitPoint;
                    resultados[i].N++;

                    if (currentEnergy < 0.001) break;

                } else { break; }
            }
        }
        return resultados;
    }
};

class source {
public:
    point p;
    double eF;
    std::vector<vector3d> Rays;

    void createRays(int n) {
        Rays.clear();
        double phi = PI * (3.0 - sqrt(5.0));
        for (int i = 0; i < n; i++) {
            double y = 1 - (i / float(n - 1)) * 2;
            double radius = sqrt(1 - y * y);
            double theta = phi * i;
            double x = cos(theta) * radius;
            double z = sin(theta) * radius;
            Rays.push_back(vector3d(x, y, z));
        }
    }
};

#endif
