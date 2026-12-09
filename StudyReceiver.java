package br.com.jgb.jarvis;
import android.app.*;import android.content.*;import android.os.Build;import java.util.Calendar;
public class StudyReceiver extends BroadcastReceiver {
 static final String PREF="jarvis", CHANNEL="study";
 static void channel(Context c){c.getSystemService(NotificationManager.class).createNotificationChannel(new NotificationChannel(CHANNEL,"Estudos Receita Federal",NotificationManager.IMPORTANCE_HIGH));}
 static PendingIntent alarm(Context c){return PendingIntent.getBroadcast(c,10,new Intent(c,StudyReceiver.class).setAction("br.com.jgb.jarvis.STUDY"),PendingIntent.FLAG_UPDATE_CURRENT|PendingIntent.FLAG_IMMUTABLE);}
 static void schedule(Context c){
  android.content.SharedPreferences p=c.getSharedPreferences(PREF,0);AlarmManager a=c.getSystemService(AlarmManager.class);a.cancel(alarm(c));if(!p.getBoolean("reminder",false))return;
  Calendar now=Calendar.getInstance();Calendar t=(Calendar)now.clone();for(int i=0;i<8;i++){boolean weekend=t.get(Calendar.DAY_OF_WEEK)==Calendar.SATURDAY||t.get(Calendar.DAY_OF_WEEK)==Calendar.SUNDAY;t.set(Calendar.HOUR_OF_DAY,p.getInt(weekend?"weekend":"weekday",weekend?8:19));t.set(Calendar.MINUTE,p.getInt(weekend?"weekendMin":"weekdayMin",0));t.set(Calendar.SECOND,0);t.set(Calendar.MILLISECOND,0);if(t.after(now))break;t.add(Calendar.DATE,1);}a.setAndAllowWhileIdle(AlarmManager.RTC_WAKEUP,t.getTimeInMillis(),alarm(c));
 }
 @Override public void onReceive(Context c,Intent i){if(Intent.ACTION_BOOT_COMPLETED.equals(i.getAction())){schedule(c);return;}if(!c.getSharedPreferences(PREF,0).getBoolean("reminder",false))return;channel(c);Calendar d=Calendar.getInstance();int day=d.get(Calendar.DAY_OF_WEEK);String h=day==Calendar.SATURDAY?"8h":day==Calendar.SUNDAY?"5h":"3h";PendingIntent open=PendingIntent.getActivity(c,1,new Intent(c,MainActivity.class),PendingIntent.FLAG_UPDATE_CURRENT|PendingIntent.FLAG_IMMUTABLE);Notification n=new Notification.Builder(c,CHANNEL).setSmallIcon(R.drawable.ic_jarvis).setContentTitle("JARVIS · Hora de estudar").setContentText("Missão ATRFB: meta de hoje "+h).setContentIntent(open).setAutoCancel(true).build();if(Build.VERSION.SDK_INT<33||c.checkSelfPermission("android.permission.POST_NOTIFICATIONS")==android.content.pm.PackageManager.PERMISSION_GRANTED)c.getSystemService(NotificationManager.class).notify(1,n);schedule(c);}
}
