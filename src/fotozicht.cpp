#include <iostream>
#include <cmath>
#include <memory>
#include <array>
#include <vector>
#include <set>
#include <optional>
#include <concepts>
#include <coroutine>
#include <exception>
#include <utility>
#include <sstream>
#include <getopt.h>
#include <exiv2/exiv2.hpp>
#include <iomanip>
#include <cassert>
#include <filesystem>

#include <QApplication>
#include <QtGui>
#include <QPushButton>
#include <QPainter>

#include "json.hpp"


//const std::string foto_fn = "bkveul-02218-130-IX-016-VeulMou.jpg";
const std::string foto_fn = "alb4-00346.jpg";

std::string l(int d)
{
   std::string str = "";
   for (int i=0; i<d; i++)
   {
      str += "   ";
   }
   return str;
}





class Persoon
{
public:
   Persoon(std::string idd, std::string nm, double xx, double yy, double rr);
   bool binnen(double xx, double yy);
   std::string get_naam()
   {
      return naam;
   }
   double get_x()
   {
      return x;
   }
   double get_y()
   {
      return y;
   }
   double get_r()
   {
      return r;
   }
   
private:
   std::string id;   
   std::string naam;
   double x;
   double y;
   double r;
};

Persoon::Persoon(std::string idd, std::string nm, double xx, double yy, double rr) :
   id(idd), naam(nm), x(xx), y(yy), r(rr)
{
}

bool Persoon::binnen(double xx, double yy)
{
   double dx = xx - x;
   double dy = yy - y;
   double dist = std::sqrt(dx*dx + dy*dy);
   
   return dist < r;   
}


class Personen
{
public:
   Personen();
   ~Personen();
   void voegbij(Persoon *p);
   Persoon *zoek(double x, double y);
   
private:
   std::vector<Persoon *> personen;
};

Personen::Personen()
{
}

Personen::~Personen()
{
   for (Persoon *p: personen)
   {
      delete p;
   }
}

void Personen::voegbij(Persoon *p)
{
   personen.push_back(p);
}


Persoon *Personen::zoek(double x, double y)
{
   for (Persoon *p: personen)
   {
      if (p->binnen(x, y))
      {
         return p;
      }
   }
   
   return nullptr;
}

// -------------- Venster ---------------
class Venster : public QWidget
{
   Q_OBJECT
private:

public:
   Venster(QWidget *parent = nullptr);
   ~Venster();
   void update();
   std::string read_exiv2();
   std::string read_xmp();
   Personen *maak_personen(std::string mano);
   void lijst_bestanden();

protected:
   void paintEvent(QPaintEvent *event) override;
   void mouseMoveEvent(QMouseEvent *event) override;
   void resizeEvent(QResizeEvent *event) override;
   void keyPressEvent(QKeyEvent *event) override;
   
private:
   Personen *personen;
   Persoon  *gevonden_persoon;
   double    factor;
   double    ima_w;
   double    ima_h;
   std::vector<std::string> bestanden;
   int       huidig;
};

#include "fotozicht.moc"


void Venster::paintEvent(QPaintEvent *)
{
   QPainter painter(this);
   QPixmap pixmap;

   if (pixmap.load(bestanden[huidig].c_str()))
   {
      double win_w  = width();
      double win_h  = height();
      ima_w  = pixmap.width();
      ima_h  = pixmap.height();
      double win_ar = win_h/win_w;
      double ima_ar = ima_h/ima_w;

      std::cout << "paint " << win_w << " " << win_h << " ";
      if (win_ar < ima_ar)
      {
         factor = win_h/ima_h;
         std::cout << " f1\n";
      }
      else
      {
         factor = win_w/ima_w;
         std::cout << " f2\n";
      }
      
      painter.scale(factor, factor);
      //painter.translate(width() / 2, height() / 2);

      //std::cout << "image " << pixmap.width() << " " << pixmap.height() << "\n";
      painter.drawPixmap( QPoint(0, 0), pixmap );

      double w = pixmap.width();
      double h = pixmap.height();
      painter.setFont(QFont("Times", 2.0/100.0*h, QFont::Bold));
      painter.setPen(QColor(192, 0, 0));
      std::stringstream ss;
      ss << w << "x" << h;
      if (personen != nullptr)
      {
         ss << " !";
      }
      if (gevonden_persoon != nullptr)
      {
         ss << " " << gevonden_persoon->get_naam();
      }
      std::string s = ss.str();
      painter.drawText(50, 5.0/100.0*h, s.c_str());
      
      std::cout << "test gevonden\n";

      if (gevonden_persoon != nullptr)
      {
         double pers_x = gevonden_persoon->get_x();
         double pers_y = gevonden_persoon->get_y();
         double pers_r = gevonden_persoon->get_r();
         
         double win_x = pers_x * w;
         double win_y = pers_y * w;
         double win_r = pers_r * w;
         std::cout << "winxyz " << win_x << " " << win_y << " " << win_r << "\n";

         double x1 = win_x - win_r;
         double y1 = win_y - win_r;
         painter.setPen(Qt::NoPen);
         QBrush brush(QColor(255, 165, 0, 96));
         painter.setBrush(brush);
         painter.drawEllipse(x1, y1, 2.0*win_r, 2*win_r);
         std::cout << "x1 y1 x2 y2 " << x1 << " " << y1 << "\n";
      }
      else
      {
         std::cout << "gevonden null\n";
      }
   }
}

void Venster::resizeEvent(QResizeEvent *event)
{
   QWidget::resizeEvent(event);
   std::cout << "resize event\n";
   repaint();
}

void Venster::mouseMoveEvent(QMouseEvent *event)
{
   double x = event->x();
   double y = event->y();
   //double prc_x = x/width();
   //double prc_y = y/height();
   //double prc_y = y/width();

   double prc_x = x/factor/ima_w;
   double prc_y = y/factor/ima_w;
   
   std::cout << "mouse move\n";
   std::cout << "   event x y " << x << " " << y << "\n";
   std::cout << "   factor " << factor << "\n";
   std::cout << "   win width " << width() << "\n";
   std::cout << "   win height " << height() << "\n";
   std::cout << "   percent x y " << prc_x << " " << prc_y << "\n";

   if (personen == nullptr)
   {
      return;
   }

   Persoon *p = personen->zoek(prc_x, prc_y);
   if (p != nullptr)
   {
      //std::cout << "gevonden\n";
      gevonden_persoon = p;
      repaint();
   }
   else
   {
      gevonden_persoon = nullptr;
      repaint();
   }
}


void Venster::keyPressEvent(QKeyEvent *event)
{
   if (event->key() == Qt::Key_Right)
   {
      if (huidig < bestanden.size() - 1)
      {
         huidig++;
         std::string mano = read_xmp();
         if (personen != nullptr)
         {
            delete personen;
            personen = nullptr;
         }
         personen = maak_personen(mano);
         repaint();
         setWindowTitle(bestanden[huidig].c_str());
      }
   }
   else
   if (event->key() == Qt::Key_Left)
   {
      if (huidig > 0)
      {
         huidig--;
         std::string mano = read_xmp();
         if (personen != nullptr)
         {
            delete personen;
            personen = nullptr;
         }
         personen = maak_personen(mano);
         repaint();
         setWindowTitle(bestanden[huidig].c_str());
      }
   }
}

// ----------- Venster ---------------

Venster::Venster(QWidget *parent)
{
   setMouseTracking(true); 
   gevonden_persoon = nullptr;
   huidig = 0;

   lijst_bestanden();
   std::string mano = read_xmp();
   std::cout << "mano " << mano << "\n";
   personen = maak_personen(mano);

   huidig = 0;
   if (bestanden.size() > 0)
   {
      setWindowTitle(bestanden[huidig].c_str());
   }
}

Venster::~Venster()
{
   if (personen != nullptr)
   {
      delete personen;
   }
}

std::string Venster::read_exiv2()
{
   try
   {
      Exiv2::Image::AutoPtr image = Exiv2::ImageFactory::open(foto_fn.c_str());
      assert(image.get() != 0);
      image->readMetadata();
      Exiv2::ExifData &exifData = image->exifData();
      if (exifData.empty())
      {
         std::cout << "exiv2 empty\n";
         std::string error("exiv2 fout");
         error += ": No Exif data found in the file";
         //throw Exiv2::Error(1, error);
         return "";
      }
      Exiv2::ExifData::const_iterator end = exifData.end();
      for (Exiv2::ExifData::const_iterator i = exifData.begin(); i != end; ++i) 
      {
         const char* tn = i->typeName();
         std::cout << std::setw(44) << std::setfill(' ') << std::left
                   << i->key() << " "
                   << "0x" << std::setw(4) << std::setfill('0') << std::right
                   << std::hex << i->tag() << " "
                   << std::setw(9) << std::setfill(' ') << std::left
                   << (tn ? tn : "Unknown") << " "
                   << std::dec << std::setw(3)
                   << std::setfill(' ') << std::right
                   << i->count() << "  "
                   << std::dec << i->value()
                   << "\n";
         return "ok";
      }
      return "";
   }
   //catch (std::exception& e) {
   //catch (Exiv2::AnyError& e) {
   catch (Exiv2::Error& e) 
   {
      std::cout << "Caught Exiv2 exception '" << e.what() << "'\n";
      return "";
   }
}

std::string Venster::read_xmp()
{
   std::string fn = bestanden[huidig];
   std::cout << "fn " << fn << "\n";

   Exiv2::XmpParser::initialize();
   ::atexit(Exiv2::XmpParser::terminate);

   try
   {
      auto image = Exiv2::ImageFactory::open(fn);
      image->readMetadata();

      const std::string& xmpPacket = image->xmpPacket();
      if (xmpPacket.empty()) 
      {
         std::string error("alb4");
         error += ": No XMP packet found in the file";
         throw Exiv2::Error(Exiv2::ErrorCode::kerErrorMessage, error);
      }
      
      // Toon xmp als string
      //std::cout << xmpPacket << "\n";

      Exiv2::XmpData xmpData;
      if (0 != Exiv2::XmpParser::decode(xmpData, xmpPacket))
      {
         std::string error("alb4");
         error += ": Failed to parse file contents (XMP packet)";
         throw Exiv2::Error(Exiv2::ErrorCode::kerErrorMessage, error);
      }
      if (xmpData.empty())
      {
         std::string error("alb4");
         error += ": No XMP properties found in the XMP packet";
         throw Exiv2::Error(Exiv2::ErrorCode::kerErrorMessage, error);
      }
      
      for (auto&& md : xmpData)
      {
         /*
         std::cout 
            //<< std::setfill(' ') << std::left << std::setw(44) 
            << md.key() << " " 
            //<< std::setw(9) << std::setfill(' ') << std::left 
            << md.typeName() << " " 
            //<< std::dec << std::setw(3) << std::setfill(' ') << std::right
            << md.count() << "  " 
            //<< std::dec 
            << md.toString() << '\n';
         */
         std::cout
            << "key: "
            << md.key() << "\n" 
            << "type: "
            << md.typeName() << "\n" 
            << "count: "
            << md.count() << "\n" 
            << "value: "
            << md.toString() << '\n';
         if (md.key() == "Xmp.exif.MakerNote")
         {
            Exiv2::XmpParser::terminate();
            return md.toString();
         }
      }
      Exiv2::XmpParser::terminate();
      
      return "";
   }
   catch (Exiv2::Error& e)
   {
      std::cout << "Caught Exiv2 exception '" << e << "'\n";
      return "";
   }
}

Personen *Venster::maak_personen(std::string jsn)
{
   Personen *personen = new Personen();
   
   if (jsn == "")
   {
      return nullptr;
   }

   nlohmann::json data = nlohmann::json::parse(jsn);
   nlohmann::json prs = data["persons"];
   for (nlohmann::json pr: prs)
   {
      std::cout << "persoon\n";
      std::cout << "   id "   << pr["id"] << "\n";
      std::cout << "   name " << pr["name"] << "\n";
      std::cout << "   x "    << pr["x"] << "\n";
      std::cout << "   y "    << pr["y"] << "\n";
      std::cout << "   r "    << pr["r"] << "\n";
      
      Persoon *persoon = new Persoon(pr["id"], pr["name"], pr["x"].get<double>(), pr["y"].get<double>(), pr["r"].get<double>());
      personen->voegbij(persoon);
   }
   
   return personen;
}


void Venster::lijst_bestanden()
{
   std::string path = ".";
   for (const auto &entry: std::filesystem::directory_iterator(path))
   {
      if (entry.path().string().ends_with(".jpg"))
      {
         std::cout << entry.path() << std::endl;
         bestanden.push_back(entry.path().string());
      }
   }
   
   sort(bestanden.begin(), bestanden.end());
}
   

// ------------- main -----------------

std::string version = "0.5.0";
std::string date    = "08/12/2025";


int main(int argc, char *argv[])
{
   /*
   int tnumber = 4;
   int opt;
   while ((opt = getopt(argc, argv, "hdn:s:")) != -1)
   {
      switch (opt)
      {
         case 'h':
            std::cout << "tantrix\n";
            std::cout << " version: " << version << "\n";
            std::cout << " date: " << date << "\n";
            std::cout << " options:\n";
            std::cout << "   -h help\n";
            std::cout << "   -n number tiles\n";
            std::cout << "   -d include dead paths\n";
            exit(0);
            break;

          case 'n':
            try
            {
               tnumber = std::stoi(optarg);
            }
            catch (std::invalid_argument &e)
            {
               std::cout << "use integer as argument for -n\n";
               exit(1);
            }
            break;

         case 's':
            try
            {
               int size = std::stoi(optarg);
            }
            catch (std::invalid_argument &e)
            {
               std::cout << "use integer as argument for -s\n";
               exit(1);
            }
            break;

         case 'd':
            deadpath = true;
            break;
      }
   }
    */   
   /*
   std::string mano = read_xmp();
   std::cout << "mano " << mano << "\n";
   Personen *prs = maak_personen(mano);
    */
   
   QApplication app(argc, argv);
   Venster venster;
   
   venster.show();
   return app.exec();
}

