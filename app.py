from flask import Flask, render_template, request,jsonify
import sqlite3
import datetime
app = Flask(__name__)
DB = 'sensor_data.db'

connect = sqlite3.connect('sensor_data.db')
connect.execute('''
    CREATE TABLE IF NOT EXISTS sensors_data (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        pir TEXT NOT NULL,
        magnet TEXT NOT NULL,
        time TEXT NOT NULL
    )
''')

@app.route('/')

@app.route('/sensors', methods=['POST'])
def sensors():
    print("in sensors")
    data = request.get_json(silent=True) or {}
    pir = data.get('pir')
    magnet = data.get('magnet')
    time=datetime.datetime.now(datetime.timezone.utc)
    print(type(pir))
    print(magnet)
    if magnet=="1" and pir=="1":
            pir="Active"
            magnet="Active"
            with sqlite3.connect(DB) as conn:
                print("inserting into sensors")
                conn.execute(
                    'INSERT INTO sensors_data (pir, magnet,time) VALUES (?, ?,?)',
                    (pir, magnet, time.isoformat(" "))
                )
                conn.commit()
            return {"seen": f"{pir} {magnet}"}
    elif pir=="1" and magnet=="0":
        pir="Active"
        magnet="broken"
        with sqlite3.connect(DB) as conn:
            print("inserting into sensors")
            conn.execute(
                'INSERT INTO sensors_data (pir, magnet,time) VALUES (?, ?,?)',
                (pir, magnet, time.isoformat(" "))
                
            )
            conn.commit()
        return {"seen": f"{pir}"}
    elif magnet=="1" and pir=="0":
        magnet="Active"
        pir="inactive"
        with sqlite3.connect(DB) as conn:
            print("inserting into sensors")
            conn.execute(
                'INSERT INTO sensors_data (pir, magnet,time) VALUES (?, ?,?)',
                                (pir, magnet, time.isoformat(" "))
            )
            conn.commit()
        return {"seen": f"{magnet}"}
    elif magnet=="0" and pir=="0":
        pir="inactive"
        magnet="broken"
        with sqlite3.connect(DB) as conn:
            print("inserting into sensors")
            conn.execute(
                'INSERT INTO sensors_data (pir, magnet,time) VALUES (?, ?,?)',
                (pir, magnet, time.isoformat(" "))
            )
            conn.commit()
        return {"seen": f"{magnet}"}
    else:
        print("not inserting")
        return render_template('index.html',data=data)


@app.route("/index")
def index():
    with sqlite3.connect(DB) as conn: 
        data = conn.execute(
            'SELECT * FROM sensors_data'
        ).fetchall()
    print(data)
    return render_template('index.html',data=data)


if __name__=='__main__':
    app.run(host="0.0.0.0", port=5000,debug=True)